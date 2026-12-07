#include "canvas.h"
#include "layer.h"
#include <cstdio>
#include <cstdlib>
#include <utility>
#include <vector>

Canvas::Canvas(int width, int height)
    : width(width), height(height) {

  this->actions = std::move(new ActionStack(*this));

  /** preview buffer */
  this->add_layer();

  /** first actual drawing layer */
  this->add_layer();
};

ActionStack *Canvas::get_actions() {
    return this->actions;
}

/**
 * Get a pointer to the currently active layer
 *
 * Returns NULL when no valid layer exists at the cursor position
 */
Layer *Canvas::get_active_layer() {
  // no available layer
  if (this->layers.size() < 1) {
    return nullptr;
  }

  // cursor pointing at an invalid (non-existent) layer
  if (this->cursor > this->layers.size() - 1) {
    return nullptr;
  }

  return &this->layers.at(this->cursor);
}

/**
 * Get a pointer to the preview buffer (first layer)
 */
Layer &Canvas::get_preview_buffer() {
  return this->layers.at(0);
}

/**
 * TODO: make it actually do something
 *
 * Compose all the layers into a single FrameBuffer
 */
FrameBuffer Canvas::compose() {
    return this->get_active_layer()->buffer();
}

/**
 * Add a layer #documentation
 */
void Canvas::add_layer() {
  this->layers.emplace_back(this->width, this->height);
}

/**
 * Does nothing if pos < 1
 * Will return bool signaling success/failure when I get a clearer idea about my
 * error model
 */
void Canvas::remove_layer(int pos) {

  if (pos < 1) {
    return;
  }

  this->layers.erase(this->layers.begin() + pos);
}
