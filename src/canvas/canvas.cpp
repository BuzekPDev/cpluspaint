#include "canvas.h"
#include "layer.h"
#include <cstdio>

Canvas::Canvas(int width, int height, ActionStack *actions)
    : width(width), height(height), actions(actions) {
        this->add_layer();
    };

/**
 * Get a pointer to the currently active layer
 *
 * Returns NULL when no valid layer exists at the cursor position
 */
Layer *Canvas::get_active_layer() {
  // no available layer
  if (this->layers.size() < 1) {
    return NULL;
  }

  // cursor pointing at an invalid (non-existent) layer
  if (this->cursor > this->layers.size() - 1) {
      return NULL;
  }

  return &this->layers.at(this->cursor);
}

/**
 * TODO:
 * 
 * compose all the layers into a single bu
 */
FrameBuffer Canvas::compose() { return this->layers.front().buffer(); }

void Canvas::add_layer() {
  this->layers.push_back(*new Layer(this->width, this->height));
}

void Canvas::remove_layer(int pos) {
  this->layers.erase(this->layers.begin() + pos);
}
