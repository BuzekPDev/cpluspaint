#include "action.h"
#include "../canvas/canvas.h"
#include "action-stack.h"
#include <exception>
#include <memory>
#include <vector>

ActionStack::ActionStack() {}

bool ActionStack::begin() {
  auto action = std::make_unique<DrawAction>();

  // already has a pending (active) event
  if (this->pending != NULL) {
    return false;
  }

  try {
    /**
     * Erase anything in front of the cursor if the cursor isnt at the end
     * Keeps the stack intact for redo if no new actions are performed after
     * undo'ing
     */
    if (this->cursor + 1 < this->actions.size()) {
      this->actions.erase(this->actions.begin() + this->cursor + 1,
                          this->actions.end());
    }

    this->actions.emplace_back(std::move(action));

    /*
     * Assign a reference to the latest action to the pending action
     * All subsequent draws are pushed to the pending action pixel data
     *
     *
     */
    this->pending = &this->actions.back();
    this->cursor++;
  } catch (std::exception e) {
    return false;
  }

  return true;
}

bool ActionStack::end() {

  // No pending action
  if (this->pending == NULL) {
    return false;
  }

  try {
    this->pending = NULL;
  } catch (std::exception e) {
    return false;
  }

  return true;
}

bool ActionStack::undo(Canvas &canvas) {
  auto &action = this->actions[this->cursor];

  // no action to undo
  if (action == NULL) {
    return false;
  }

  action->undo(canvas);
  this->cursor--;

  return true;
}

std::vector<std::unique_ptr<Action>> *ActionStack::all() {
  return &this->actions;
}

std::unique_ptr<Action> *ActionStack::get_pending() { return this->pending; }

void DrawAction::execute(Canvas &canvas) {
  Layer *layer = canvas.get_active_layer();
  FrameBuffer &buffer = layer->buffer();

  auto start = this->data.begin();

  for (int i = 0; i < this->data.size(); i++) {
    Pixel px = this->data.at(i);
    int pos = px.y * canvas.width + px.x;

    buffer[pos] = this->rgba;
  }
};

void DrawAction::undo(Canvas &canvas) {
  Layer *layer = canvas.get_active_layer();
  FrameBuffer &buffer = layer->buffer();

  auto start = this->data.begin();

  for (int i = 0; i < this->data.size(); i++) {
    Pixel px = this->data.at(i);
    int pos = px.y * canvas.width + px.x;

    buffer[pos] = { 0, 0, 0, 255 };
  }
}
