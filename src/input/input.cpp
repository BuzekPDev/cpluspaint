#include "input.h"
#include "../actions/action.h"
#include "../canvas/canvas.h"
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_keycode.h>
#include <cstdio>
#include <memory>

Input::Input(State *state, ActionStack *actions, Canvas *canvas) {
  this->state = state;
  this->actions = actions;
  this->canvas = canvas;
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

        std::unique_ptr<Action> *pending = this->actions->get_pending();

        if (pending != NULL) {
          Action *action = pending->get();

          if (action != NULL) {

              if (auto *draw_action = dynamic_cast<DrawAction*>(pending->get())) {
                  draw_action->data.push_back({x, y});
              }
          }
        }
      }
      break;
    }
    case SDL_MOUSEBUTTONDOWN: {
      if (event.button.button == SDL_BUTTON_LEFT) {
        state->is_pressed = true;
        actions->begin();
      }

      break;
    }
    case SDL_MOUSEBUTTONUP: {
      if (event.button.button == SDL_BUTTON_LEFT) {
        this->state->is_pressed = false;

        std::unique_ptr<Action> *pending = this->actions->get_pending();

        if (pending != NULL) {
          Action *action = pending->get();

          if (action != NULL) {
              if (auto *draw_action = dynamic_cast<DrawAction*>(pending->get())) {
                  draw_action->execute(*this->canvas);
              }
          }
        }

        actions->end();
      }

      break;
    }
    case SDL_KEYDOWN: {
        switch (event.key.keysym.sym) {
        case SDLK_z:
            if (event.key.keysym.mod & KMOD_CTRL) {
                actions->undo(*this->canvas);
            }
            break;
        }
    }
    case SDL_MOUSEWHEEL: {
      break;
    }
    }
  }
}
