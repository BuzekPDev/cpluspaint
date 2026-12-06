#ifndef CANVAS_H
#define CANVAS_H

#include <vector>
#include "layer.h"
#include "../helpers.h"
#include "../actions/action-stack.h"

class Canvas {
    private:
        std::vector<Layer> layers;
        int cursor = 0;
        ActionStack *actions;

    public:
        Canvas(int width, int height, ActionStack *actions);

        int width, height;

        ActionStack *get_actions();
        Layer *get_active_layer();
        FrameBuffer compose();

        void resize(int width, int height);
        void add_layer();
        void remove_layer(int pos);
};

#endif
