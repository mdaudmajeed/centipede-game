# Orbit Breaker

An endless arcade shooter built with C++17 and SFML 2.6. Steer a starfighter across the bottom of the screen and destroy each 20-segment centipede before it hits your ship.

![Orbit Breaker gameplay](preview.png)

## Play

| Key | Action |
| --- | --- |
| Enter or click | Start or replay |
| A / D or left / right arrows | Move |
| Space | Hold to fire |
| P | Pause or resume |
| Hold left mouse button and drag | Steer and fire |
| Esc | Quit |

Body hits remove one segment for 100 points. Head hits remove up to three for 350. Clear a wave for 500 bonus points and another 20 segments. The centipede accelerates as it shrinks. Each new centipede starts slightly faster than the previous one did. The increases taper off as the waves progress.

## Survival and replay

You start with three hull points. A direct hit from a scout or tank costs one point unless your shield is active. The run ends at zero hull. **Touching the centipede’s head or any body segment ends the run instantly**, even with a shield or extra hull. If you dodge it, the centipede sweeps back up the screen.

Game Over shows what hit you, your final score, the wave you reached and your best score since opening the game. Press Enter or click to start over at wave one. Esc quits and clears the session best.

## Aliens and drops

| Alien | Hits | Attack | Catch its green drop |
| --- | --- | --- | --- |
| Pink scout | 1 | Aimed shot | 3X gives six seconds of rapid triple fire |
| Purple jammer | 2 | Slows movement for three seconds | +1 clears slowdown and repairs one hull point, up to five |
| Gold tank | 4 | Three-shot spread | SH blocks alien shots and slowdown for six seconds |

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
- **tests/level.cpp** checks movement, turning, pause, power-up collection and expiry, fatal collisions, replay and 100 increasingly fast wave transitions. Run `make test` with a C++17 compiler. The simulation tests require no graphics display.

The ship, creatures and space background are AI-generated artwork created for this game. The bundled font is an ASCII subset of DejaVu Sans Mono Bold. See [font license](assets/font-license.txt).
