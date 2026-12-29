# Recipe for the Singularity container of the console version.
# GitHub Actions builds and uploads it, see .github/workflows/create_singularity_container.yaml
#
# Build:
#   sudo singularity build city_of_thieves.sif Singularity
# Run:
#   ./city_of_thieves.sif

Bootstrap: docker
From: ubuntu:24.04
Stage: build

%files
    . /city_of_thieves

%post
    apt-get update
    apt-get install --yes --no-install-recommends g++ make qtbase5-dev libboost-all-dev
    cd /city_of_thieves
    make console

Bootstrap: docker
From: ubuntu:24.04
Stage: final

%files from build
    /city_of_thieves/Console/CityOfThievesConsole /usr/local/bin/CityOfThievesConsole

%post
    apt-get update
    apt-get install --yes --no-install-recommends libstdc++6
    rm -rf /var/lib/apt/lists/*

%runscript
    exec /usr/local/bin/CityOfThievesConsole "$@"

%labels
    Author Richel Bilderbeek
    Source https://github.com/richelbilderbeek/city_of_thieves

%help
    The console version of City of Thieves, a text adventure game.
    Website: https://richelbilderbeek.github.io/city_of_thieves
