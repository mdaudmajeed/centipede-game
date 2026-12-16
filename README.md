# Orbit Breaker

An endless arcade shooter built with C++17 and SFML 2.6. Steer a starfighter across the bottom of the screen and destroy all 20 segments before the swarm reaches the pink line.

![Orbit Breaker gameplay](preview.png)

## Play

| Key | Action |
| --- | --- |
| Enter | Start |
| A / D or left / right arrows | Move |
| Space | Hold to fire |
| P | Pause or resume |
| Hold left mouse button and drag | Steer and fire |
| Esc | Quit |

Body hits remove one segment for 100 points. Head hits remove up to three for 350. Clear a wave for 500 bonus points and another 20 segments. The swarm accelerates as it shrinks and each new wave starts faster through wave 13.

Lose your last hull point or let the swarm cross the pink line and your ship automatically repairs. You retry the current wave with three hull points, three seconds of protection and a 500-point penalty. Scores never drop below zero. Press Esc to end the run.

| Alien | Hits | Attack | Catch its green drop |
| --- | --- | --- | --- |
| Pink scout | 1 | Aimed shot | 3X gives six seconds of rapid triple fire |
| Purple jammer | 2 | Slows movement for three seconds | +1 clears slowdown and repairs one hull point, up to five |
| Gold tank | 4 | Three-shot spread | SH protects against damage and slowdown for six seconds |

## Build and run

Run these commands from the repository root. The game reads the assets directory at launch.

### macOS

With Xcode Command Line Tools and Homebrew installed:

```sh
brew install sfml@2
make run
```

### Debian 13 or Ubuntu 24.04

```sh
sudo apt install build-essential libsfml-dev
make run
```

Use SFML 2.x. SFML 3 has a different API.

## Code guide

- **src/Level.hpp** contains the simulation. Player manages movement and cooldowns. Centipede samples a zigzag path at fixed distances so each segment follows the head around corners. Saucer aims at the ship's position when firing. Level resolves collisions and state changes.
- **src/main.cpp** contains Game, which loads PNG textures, handles keyboard input, draws the HUD and advances the simulation at a fixed 120 ticks per second.
- **tests/level.cpp** checks movement, turning, pause, power-up collection and expiry, automatic retries and 100 wave transitions. Run `make test` with a C++17 compiler. The simulation tests require no graphics display.

The ship, creatures and space background are AI-generated artwork created for this game. The bundled font is an ASCII subset of DejaVu Sans Mono Bold. See [font license](assets/font-license.txt).
