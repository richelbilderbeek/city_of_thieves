# Recipe for the Docker image of the console version.
# GitHub Actions builds and uploads it, see .github/workflows/create_docker_image.yaml
#
# Build:
#   ./scripts/build_docker_image.sh
# Run:
#   docker run --rm --interactive --tty city_of_thieves
# Run the uploaded image:
#   docker run --rm --interactive --tty richelbilderbeek314/city_of_thieves

FROM ubuntu:24.04 AS build

RUN apt-get update \
  && apt-get install --yes --no-install-recommends g++ make qtbase5-dev libboost-all-dev
COPY . /city_of_thieves
WORKDIR /city_of_thieves
RUN make console

FROM ubuntu:24.04

LABEL org.opencontainers.image.title="City of Thieves" \
  org.opencontainers.image.description="The console version of City of Thieves, a text adventure game" \
  org.opencontainers.image.authors="Richel Bilderbeek" \
  org.opencontainers.image.source="https://github.com/richelbilderbeek/city_of_thieves" \
  org.opencontainers.image.url="https://richelbilderbeek.github.io/city_of_thieves"

RUN apt-get update \
  && apt-get install --yes --no-install-recommends libstdc++6 tini \
  && rm -rf /var/lib/apt/lists/*
COPY --from=build /city_of_thieves/Console/CityOfThievesConsole /usr/local/bin/CityOfThievesConsole
USER ubuntu
WORKDIR /home/ubuntu
# Without tini, one cannot quit the game with Ctrl+C
ENTRYPOINT ["/usr/bin/tini", "--", "/usr/local/bin/CityOfThievesConsole"]
