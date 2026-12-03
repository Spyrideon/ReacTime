ReacTime - Reaction Time Tester

A simple program that measures a user's reaction time using randomized delays and visual feedback. 
The project allows running multiple reaction tests, storing the results, and visualizing reaction times on a graph.

---- Overview ----
This project is designed to test how fast a user reacts to a visual stimulus. 
Each test includes an unknown (random) delay to prevent anticipation. 
Once the delay ends, the screen changes and the user must click as quickly as possible. The reaction time is recorded and saved for analysis.

Over multiple tests, the collected data can be displayed in a graph to compare reaction times across different delays.

---- Features ----
  Run any number of reaction time tests
  Randomized, unknown delay before each test
  Visual cue indicating when to click
  Measures reaction time with high precision
  Stores reaction times for later analysis
  Displays results in a graph
  Reaction time vs. delay
  Easy comparison across tests

  ---- Tech ----
  Programming Language: C++
  Visualization Library: SFML 3
  Build System: CMake (C++17)


  ---- Building (CLion) ----
  The project uses CMake. SFML 3.0.2 is downloaded and built automatically on the first
  CMake run (needs Git and an internet connection), so nothing has to be installed by hand.

  1. In CLion, choose File > Open and select the folder that contains CMakeLists.txt.
  2. Accept the default CMake profile (Debug) and toolchain (bundled MinGW is fine).
     The first configure takes a few minutes while SFML is fetched and compiled.
  3. Pick the "ReacTime" run configuration and press Run.

  The assets/ folder is copied next to the executable after every build, so the textures
  and font load from the build folder (e.g. cmake-build-debug/).

  Command line:
    cmake -S . -B build
    cmake --build build
    cd build && ./ReacTime

  Linux needs the X11/OpenGL dev packages SFML uses, e.g. on Ubuntu:
    sudo apt install libx11-dev libxrandr-dev libxcursor-dev libxi-dev libudev-dev libgl1-mesa-dev libfreetype-dev

  Visual Studio 2022 can open the same folder directly (File > Open > Folder) via its CMake support.


  This project is licensed under the MIT License – feel free to use, modify, and distribute it.
