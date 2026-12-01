

#include "sdlpp/events.hpp"
#include "sdlpp/render.hpp"
#include "sdlpp/window.hpp"
#include "worldimpl.h"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

int main(int argc, char **argv) {
    const auto width = 300;
    const auto height = 300;

    // Static, so that they outlive main() in the browser, where the main
    // loop is driven by emscripten_set_main_loop().
    static auto window = sdl::Window{"hello",
                                     SDL_WINDOWPOS_CENTERED,
                                     SDL_WINDOWPOS_CENTERED,
                                     width,
                                     height,
                                     SDL_WINDOW_SHOWN};

    static auto renderer = sdl::Renderer{
        window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC};

    static bool running = true;

    static auto world = WorldImpl{{width, height}};

    renderer.drawBlendMode(SDL_BLENDMODE_BLEND);

    auto frame = [] {
        while (auto event = sdl::pollEvent()) {
            world.controls.handleEvent(*event);

            if (event->type == SDL_QUIT) {
                running = false;
            }
        }

        world.update(world);

        renderer.drawColor(0, 30, 0, 255);
        renderer.fillRect();

        world.draw(renderer);

        renderer.present();
    };

#ifdef __EMSCRIPTEN__
    emscripten_set_main_loop(frame, 0, true);
#else
    while (running) {
        frame();
    }
#endif
}
