#!/bin/bash
#
# Build the Docker image of the console version
#
# Usage, from the repository's root folder:
#
#   ./scripts/build_docker_image.sh
#
docker build --tag city_of_thieves .
