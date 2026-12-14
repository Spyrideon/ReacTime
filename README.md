# ReacTime

A tiny C++ app that tells you how slow your reflexes really are.

The screen goes red, you wait (no cheating, the delay is random), it turns green, you click. ReacTime writes down how long that took and throws every result onto a graph.

<img width="1200" height="673" alt="ReacTime-Screenshot" src="https://github.com/user-attachments/assets/197ed430-0898-4e45-818d-9607049f818e" />

## What it does

- **Three test modes**: single click, multi click (up to 50 in a row) and "click the target", where a target pops up somewhere random and you have to hit it
- **A settings menu** with sliders for click count, min/max delay and target size
- **No jumping the gun**: clicking too early counts as a false start, and clicking next to the target counts as a miss
- **Stats** after each test: average, best and worst time
- **A graph** of delay vs. reaction time, and hovering a point shows its exact values

## Building it

You need CMake (3.24+), a C++17 compiler and Git. SFML 3.0.2 gets downloaded and built for you on the first CMake run, so the first configure takes a few minutes. Go grab a snack.

**CLion:** open the folder, accept the default CMake profile, pick the `ReacTime` run configuration and hit Run.

**Command line:**

```sh
cmake -S . -B build
cmake --build build
cd build && ./ReacTime
```

The `assets/` folder is copied next to the executable after every build, so textures and the font just work.

On Linux you'll also need the usual SFML dependencies, e.g. on Ubuntu:

```sh
sudo apt install libx11-dev libxrandr-dev libxcursor-dev libxi-dev libudev-dev libgl1-mesa-dev libfreetype-dev
```

## Built with

C++17, [SFML 3](https://www.sfml-dev.org/), CMake, and a questionable amount of clicking.

## License

MIT. Do whatever you want with it, just don't blame it for your reaction time.
