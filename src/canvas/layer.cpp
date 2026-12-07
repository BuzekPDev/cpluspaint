#include "layer.h"
#include "../helpers.h"
#include <cstring>

Layer::Layer(int width, int height): width(width), height(height) {
    this->frame_buffer.resize(width*height);
};

bool Layer::is_visible() {
    return this->visible;
};

FrameBuffer &Layer::buffer() {
    return this->frame_buffer;
};

void Layer::clear() {
    memset(this->buffer().data(), 0,this->buffer().size() * sizeof(RGBA));
};
