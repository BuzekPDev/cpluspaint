#include "action.h"
#include "../canvas/canvas.h"
#include "action-stack.h"
#include <cstdio>
#include <memory>
#include <vector>

ActionStack::ActionStack(Canvas &canvas) : canvas(canvas) {}

bool ActionStack::push(Action *action) {
  action->execute(this->canvas);
  std::unique_ptr<Action> action_ptr(action);

  if (this->cursor < this->max) {
    this->actions.resize(this->cursor + 1);
  }

  this->actions.emplace_back(std::move(action_ptr));
  this->max = ++this->cursor;

  return true;
};

bool ActionStack::pop(Action *action) {
  // TODO: implement lol
  return true;
};

bool ActionStack::undo() {
  if (this->cursor < 0) {
    return false;
  }

  auto &action = this->actions[this->cursor];

  // no action to undo
  if (action == NULL) {
    return false;
  }

  action->undo(this->canvas);
  this->cursor--;

  return true;
}

std::vector<std::unique_ptr<Action>> *ActionStack::all() {
  return &this->actions;
}

void DrawAction::execute(Canvas &canvas) {

  // get the active
  Layer *layer = canvas.get_active_layer();
  FrameBuffer &buffer = layer->buffer();

  for (int i = 0; i < this->data.size(); i++) {
    Pixel px = this->data.at(i);
    int pos = px.y * canvas.width + px.x;

    buffer[pos] = this->rgba;
  }
};

void DrawAction::undo(Canvas &canvas) {
  Layer *layer = canvas.get_active_layer();
  FrameBuffer &buffer = layer->buffer();

  for (int i = 0; i < this->data.size(); i++) {
    Pixel px = this->data.at(i);
    int pos = px.y * canvas.width + px.x;

    buffer[pos] = {0, 0, 0, 255};
  }
}

/**
 * Temporary, the execute method will eventually receive likely some Context or something
 * for now I just need a way to differentiate between drawing to the preview buffer and
 * raw layer
 */
void DrawAction::stage(Canvas &canvas) {

  // get the active
  Layer &layer = canvas.get_preview_buffer();
  FrameBuffer &buffer = layer.buffer();

  for (int i = 0; i < this->data.size(); i++) {
    Pixel px = this->data.at(i);

    int pos = px.y * canvas.width + px.x;
    buffer[pos] = this->rgba;
  }
};
