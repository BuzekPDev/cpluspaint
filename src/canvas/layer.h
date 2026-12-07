#ifndef LAYER_H
#define LAYER_H

#include "../helpers.h"

class Layer {
    private:
        FrameBuffer frame_buffer;
        bool visible;
        int width, height;

    public:
        Layer(int width, int height);

        FrameBuffer &buffer();
        bool is_visible();
        void clear();
};

#endif
