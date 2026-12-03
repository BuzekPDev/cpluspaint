#include "input.h"
#include <SDL2/SDL_events.h>
#include <vector>

Input::Input(State *state, std::vector<Pixel> *pixels) {
  this->state = state;
  this->pixels = pixels;
};

void Input::poll() {
  SDL_Event event;

  while (SDL_PollEvent(&event)) {
    switch (event.type) {
        case SDL_QUIT: {
            this->state->is_running = false;
            break;
        }
        case SDL_MOUSEMOTION: {
          if (this->state->is_pressed) {
            int x = event.motion.x;
            int y = event.motion.y;

            this->pixels->push_back({x, y});
          }
          break;
        }
        case SDL_MOUSEBUTTONDOWN: {
          if (event.button.button == SDL_BUTTON_LEFT) {
            state->is_pressed = true;
          }

          break;
        }
        case SDL_MOUSEBUTTONUP: {
          if (event.button.button == SDL_BUTTON_LEFT) {
            this->state->is_pressed = false;
          }

          break;
        }
        case SDL_MOUSEWHEEL: {
          break;
        }
    }
  }
}
