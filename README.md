# Orbit Breaker

A one-level arcade shooter built with C++17 and SFML 2.6. Steer a starfighter across the bottom of the screen and destroy all 13 segments before the swarm reaches the pink line.

![Orbit Breaker gameplay](preview.png)

## Play

| Key | Action |
| --- | --- |
| Enter | Start or replay |
| A / D or left / right arrows | Move |
| Space | Hold to fire |
| P | Pause or resume |
| Esc | Quit |

Each hit shortens the chain and increases its speed. Body hits earn 100 points and head hits earn 200. The green bar shows the remaining swarm strength.

Dodge the pink shots aimed at your ship. You have three hull points and a brief shield after each hit. Destroy a saucer for 250 points and catch its green **3X** drop for six seconds of faster, three-way fire.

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
- **tests/level.cpp** checks movement, turning, pause, power-up collection and expiry, defeat and victory. Run `make test` with a C++17 compiler. The simulation tests require no graphics display.

The ship, creatures and space background are AI-generated artwork created for this game. The bundled font is an ASCII subset of DejaVu Sans Mono Bold. See [font license](assets/font-license.txt).
