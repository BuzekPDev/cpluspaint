#include "layer.h"

Layer::Layer(int width, int height) {
    this->width = width;
    this->height = height;
    this->frame_buffer.resize(width*height);
    // this->frame_buffer.
}

bool Layer::is_visible() {
    return this->visible;
}

FrameBuffer &Layer::buffer() {
    return this->frame_buffer;
}
