#include "input.h"
#include "../actions/action.h"
#include "../canvas/canvas.h"
#include "../tools/tool.h"
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_keycode.h>
#include <cstdio>

Input::Input(State *state, Canvas *canvas, Toolbelt *toolbelt)
    : state(state), canvas(canvas), toolbelt(toolbelt) {};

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

        Tool *tool = toolbelt->get_active_tool();

        tool->update(x, y);

        if (auto *stateful_tool = dynamic_cast<StatefulTool *>(tool)) {
          auto *pending_action = stateful_tool->get_state();

          if (DrawAction *draw_action = dynamic_cast<DrawAction *>(pending_action)) {
            draw_action->stage(*this->canvas);
          }
        }
      }
      break;
    }
    case SDL_MOUSEBUTTONDOWN: {
      if (event.button.button == SDL_BUTTON_LEFT) {
        state->is_pressed = true;

        int x = event.motion.x;
        int y = event.motion.y;
        this->toolbelt->get_active_tool()->begin(x, y);
      }

      break;
    }
    case SDL_MOUSEBUTTONUP: {
      if (event.button.button == SDL_BUTTON_LEFT) {
        this->state->is_pressed = false;

        int x = event.motion.x;
        int y = event.motion.y;
        Action *action = this->toolbelt->get_active_tool()->finish(x, y);

        if (action != nullptr) {
          this->canvas->get_actions()->push(action);
          this->canvas->get_preview_buffer().clear();
        }

      }

      break;
    }
    case SDL_KEYDOWN: {
      switch (event.key.keysym.sym) {
      case SDLK_z:
        if (event.key.keysym.mod & KMOD_CTRL) {
          this->canvas->get_actions()->undo();
        }
        break;
      }

      break;
    }
    case SDL_MOUSEWHEEL: {
      break;
    }
    }
  }
}
