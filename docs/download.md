# Downloads

The latest version can be [played online](play.md),
also at [itch.io](https://richelbilderbeek.itch.io/city-of-thieves),
without downloading anything.

Most downloads are older versions.
[NEWS](NEWS.md) shows what has changed since then.

| System | Version | Download |
| --- | --- | --- |
| Arch Linux, console version only | 1.8 | [AUR package](https://aur.archlinux.org/packages/cityofthieves-cli/) |
| Docker, console version only | Latest | [See below](#docker-image) |
| Linux, console and desktop version | 1.8 | [Zip file](https://github.com/richelbilderbeek/city_of_thieves/releases/download/v1.8/CityOfThieves.zip) |
| Nintendo DS, no longer maintained | 1.8 | [Same zip file](https://github.com/richelbilderbeek/city_of_thieves/releases/download/v1.8/CityOfThieves.zip) |
| Singularity, console version only | Latest | [See below](#singularity-container) |

There is no download for Windows: there, please [play online](play.md)
or use the [Docker image](#docker-image).

The versions in the zip file from GitHub call themselves version 1.7 by mistake.

## Docker image

With the [Docker image](https://hub.docker.com/r/richelbilderbeek314/city_of_thieves),
the game can be played on all computers that have
[Docker](https://www.docker.com), such as those with Linux, macOS or Windows.
To download it and play the game in it:

```bash
docker run --rm --interactive --tty richelbilderbeek314/city_of_thieves
```

The game is downloaded once.
To download a newer version:

```bash
docker pull richelbilderbeek314/city_of_thieves
```

## Singularity container

With the Singularity container, the game can be played on HPC clusters,
where Docker is usually not allowed.
To download the [Singularity container](https://github.com/richelbilderbeek/city_of_thieves/pkgs/container/city_of_thieves):

```bash
singularity pull oras://ghcr.io/richelbilderbeek/city_of_thieves:latest
```

To play the game in it:

```bash
./city_of_thieves_latest.sif
```
