#!/usr/bin/env python3
"""Update the page of the Docker image at Docker Hub.

The text is in `.github/docker_hub_overview.md`.

Needs these environment variables:

- DOCKERHUB_USERNAME: the Docker Hub username
- DOCKERHUB_TOKEN: a Docker Hub access token with read, write and delete access

Usage, from the root folder:

  ./scripts/update_docker_hub_page.py
"""

import json
import os
import sys
import urllib.error
import urllib.request

# Docker Hub allows at most 100 characters
DESCRIPTION = 'City of Thieves: slay the Night Prince in this free text adventure, in your terminal'


def send(method, url, data, token=None):
    """Send JSON to Docker Hub, returns its answer."""
    headers = {'Content-Type': 'application/json'}
    if token:
        headers['Authorization'] = f'Bearer {token}'
    request = urllib.request.Request(
        f'https://hub.docker.com/v2/{url}',
        data=json.dumps(data).encode(), headers=headers, method=method
    )
    with urllib.request.urlopen(request, timeout=60) as response:
        return json.load(response)


def main():
    """Log in and update the page."""
    assert len(DESCRIPTION) <= 100
    username = os.environ['DOCKERHUB_USERNAME']
    with open('.github/docker_hub_overview.md', encoding='utf-8') as file:
        overview = file.read()
    try:
        token = send('POST', 'auth/token', {
            'identifier': username, 'secret': os.environ['DOCKERHUB_TOKEN']
        })['access_token']
        send('PATCH', f'repositories/{username}/city_of_thieves/', {
            'description': DESCRIPTION, 'full_description': overview
        }, token)
    except urllib.error.HTTPError as error:
        sys.exit(f'ERROR: Docker Hub answers {error.code}: {error.read().decode()[:300]}')
    print('OK: the page at Docker Hub is updated')


if __name__ == '__main__':
    main()
