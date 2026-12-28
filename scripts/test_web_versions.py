#!/usr/bin/env python3
"""Check that both online versions of the game can be played on a built website.

Usage, where the website is served at the URL:

  ./scripts/test_web_versions.py http://localhost:8000

Saves screenshots of the desktop version as 'web_desktop_[number].png'
and of the console version on a phone as 'web_console_phone.png'
"""

import io
import sys
import time

from PIL import Image, ImageChops
from playwright.sync_api import sync_playwright

MAX_N_SECS = 120


def wait_until(is_done, description):
    """Wait until something is true"""
    end = time.time() + MAX_N_SECS
    while time.time() < end:
        if is_done():
            print(f"OK: {description}")
            return
        time.sleep(0.5)
    raise AssertionError(f"This did not happen: {description}")


def test_console(page, url):
    """Show the teaser in the console version"""
    page.goto(f"{url}/play/game.html")
    page.locator("#input:enabled").wait_for(timeout=MAX_N_SECS * 1000)
    assert "Start game" in page.locator("#output").inner_text()
    page.locator("#input").fill("1")
    page.keyboard.press("Enter")
    wait_until(lambda: page.locator("#output").inner_text().count("Start game") == 2,
               "the console version shows the teaser, then the menu")


def test_console_on_phone(page, url):
    """The console version wraps its text at the width of a phone"""
    normal_size = page.viewport_size
    page.set_viewport_size({"width": 360, "height": 640})
    test_console(page, url)
    text = page.locator("#output").inner_text()
    assert max(len(line) for line in text.split("\n")) > 80, \
        "the game itself breaks the lines of the teaser"
    assert page.evaluate("""() => {
        const output = document.getElementById("output");
        return output.scrollWidth <= output.clientWidth
          && document.documentElement.scrollWidth <= window.innerWidth;
    }"""), "the text is wider than the phone"
    page.screenshot(path="web_console_phone.png")
    print("OK: the console version wraps its text at the width of a phone")
    page.set_viewport_size(normal_size)


def test_desktop(page, url):
    """Show the teaser in the desktop version, then quit"""
    def look():
        return Image.open(io.BytesIO(page.screenshot())).convert("RGB")

    def count_green(image):
        """The number of pixels of text"""
        green = image.split()[1].histogram()
        return sum(green[200:])

    def is_still():
        """Is nothing being written?"""
        before = look()
        time.sleep(2)
        return ImageChops.difference(before, look()).getbbox() is None

    page.goto(f"{url}/play/desktop/")
    page.locator("#start").click()
    page.locator("#screen canvas").first.wait_for(state="attached", timeout=MAX_N_SECS * 1000)
    wait_until(lambda: count_green(look()) > 2000, "the desktop version shows text")
    wait_until(is_still, "the desktop version waits for a choice")
    menu = look()
    menu.save("web_desktop_1.png")

    page.keyboard.press("1")
    wait_until(lambda: ImageChops.difference(menu, look()).getbbox() is not None,
               "the desktop version reacts to a key")
    time.sleep(3)
    look().save("web_desktop_2.png")
    page.keyboard.press("x")
    wait_until(is_still, "the desktop version shows the teaser")
    look().save("web_desktop_3.png")

    is_playing = page.evaluate("!document.getElementById('music').paused")
    print(f"Is the music playing? {is_playing}")

    page.keyboard.press("6")
    wait_until(lambda: page.locator("#start").is_visible(), "the desktop version can be quit")


def main():
    """Test both versions"""
    url = sys.argv[1].rstrip("/")
    errors = []
    with sync_playwright() as playwright:
        browser = playwright.chromium.launch()
        page = browser.new_page(viewport={"width": 1100, "height": 750})
        page.on("pageerror", lambda error: errors.append(str(error)))
        page.on("console", lambda m: print(f"console: {m.text}"))
        try:
            test_console(page, url)
            test_console_on_phone(page, url)
            test_desktop(page, url)
        finally:
            page.screenshot(path="web_desktop_last.png")
            print(f"Errors on the page: {errors}")
        browser.close()
    assert not errors


if __name__ == "__main__":
    main()
