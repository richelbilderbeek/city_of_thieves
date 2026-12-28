#!/usr/bin/env python3
"""Update the links in the 'Proof' column of the requirements.

Each requirement that is done links to its test, of which the documentation
starts with '/// Tests R1.2: ', where R1.2 is the number of the requirement.

Usage, from the root folder:

  ./scripts/update_requirement_proof.py
"""

import pathlib
import re
import sys

URL = "https://github.com/richelbilderbeek/city_of_thieves/blob/main/"
REQUIREMENTS = pathlib.Path("docs/requirements.md")


def find_tests():
    """Get the file and line number of the test of each requirement"""
    tests = {}
    for path in sorted(pathlib.Path("ClassesTest").glob("*.cpp")):
        for number, line in enumerate(path.read_text().splitlines(), start=1):
            match = re.match(r"/// Tests (R[\d.]+): ", line)
            if match:
                if match[1] in tests:
                    sys.exit(f"{match[1]} is tested more than once")
                tests[match[1]] = f"{URL}{path}#L{number}"
    return tests


def main():
    tests = find_tests()
    lines = REQUIREMENTS.read_text().split("\n")
    for index, line in enumerate(lines):
        match = re.match(r"(\| (R[\d.]+) \|.*\| Done \|)(.*)\|$", line)
        if match:
            if match[2] not in tests:
                sys.exit(f"{match[2]} is done, but has no test")
            other_proof = re.sub(r"^ (\[1\]\([^)]*\))?", "", match[3]).rstrip()
            lines[index] = f"{match[1]} [1]({tests[match[2]]}){other_proof} |"
    REQUIREMENTS.write_text("\n".join(lines))


if __name__ == "__main__":
    main()
