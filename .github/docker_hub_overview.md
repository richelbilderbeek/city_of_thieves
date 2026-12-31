# City of Thieves

**Slay the Night Prince in this text adventure, in your terminal.**

Port Blacksand is a city of pirates, thieves and trolls.
Somewhere in its streets, a wizard knows how to defeat Zanbar Bone,
the Night Prince. Can you find him, and live to tell?

City of Thieves is a free and open source game
after the gamebook with the same name by Ian Livingstone.

![The game in a terminal](https://raw.githubusercontent.com/richelbilderbeek/city_of_thieves/main/docs/screenshots/city_of_thieves_docker.png)

## Play

```bash
docker run --rm --interactive --tty richelbilderbeek314/city_of_thieves
```

Then type the number of your choice and press Enter.

- To quit, choose 'Quit' in the main menu, or press Ctrl+C
- The text appears at reading speed, to draw you into the story
- The game does not save: each adventure is played in one go

## Update

```bash
docker pull richelbilderbeek314/city_of_thieves
```

## Tags

| Tag | Description |
| --- | --- |
| `latest` | The newest version, for all computers below |
| `amd64` | For most computers |
| `arm64` | For a 64-bit Raspberry Pi and newer Apple computers |

The images are updated at each change of the code.
They are based on Ubuntu 24.04 and only contain the console version.
They are built and tested by
[GitHub Actions](https://github.com/richelbilderbeek/city_of_thieves/actions/workflows/create_docker_image.yaml),
from [this Dockerfile](https://github.com/richelbilderbeek/city_of_thieves/blob/main/Dockerfile).

## No Docker? Play online

- [Play in your browser](https://richelbilderbeek.github.io/city_of_thieves/play/)
- [Play at itch.io](https://richelbilderbeek.itch.io/city-of-thieves)

## Links

- [Website](https://richelbilderbeek.github.io/city_of_thieves/)
- [Stuck? There is a solution](https://richelbilderbeek.github.io/city_of_thieves/misc/solution/),
  which contains spoilers
- [Source code](https://github.com/richelbilderbeek/city_of_thieves)
- [Report a problem](https://github.com/richelbilderbeek/city_of_thieves/issues)
- [License](https://github.com/richelbilderbeek/city_of_thieves/blob/main/LICENSE)
- To cite the game, use [10.5281/zenodo.25760370](https://doi.org/10.5281/zenodo.25760370)
