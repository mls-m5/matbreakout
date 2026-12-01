# matbreakout

A small, unfinished breakout game in C++ with SDL2 (2021). A ball bounces
on a bar and on bricks, with particles on every bounce; a ball that falls
out below explodes and a new one starts. The left and right arrow keys
move the bar.

## Building

With CMake (the old `Matmakefile` for matmake2 is kept, but CMake is the
documented way). It needs SDL2:

    git submodule update --init
    cmake -S . -B build
    cmake --build build
    ./build/matbreakout

For the web, with Emscripten:

    emcmake cmake -S . -B build-web
    cmake --build build-web

This gives `build-web/matbreakout.html`. Set `-DWEB_SHELL_FILE=<file>` to
use another Emscripten shell page.

## Status

- Unfinished: the collision with the bricks does not work properly (the
  last commits say so), and there is no score, levels or end of game.
- Native: builds with current gcc and clang and runs. The `sdlpp`
  submodule was moved to a later commit of sdlpp (2021-12-07, "Add missing
  include"), because the old one lacked `#include <string_view>`; the only
  change that needed in the game was `sdl::pollEvents()` →
  `sdl::pollEvent()`.
- Web: the main loop runs through `emscripten_set_main_loop`; the window,
  renderer and world are static so that they outlive `main()`. Not tested
  in a browser yet.
