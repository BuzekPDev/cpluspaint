#ifndef CANVAS_H
#define CANVAS_H

#include <vector>
#include "layer.h"
#include "../helpers.h"
#include "../actions/action-stack.h"

class Canvas {
    private:
        /*
         * Layer vec
         * Layers 0 is always reserved as a preview buffer
         *   - where the in-progress drawing action is staged
         *   - always rendered right above the currently selected layer
         *   - cannot be selected and removed
         *
         * more layers may be reserved in the future. Or not.
         */
        std::vector<Layer> layers;
        int cursor = 1;

        /*
         * Action stack currently belongs to a canvas as all action are planned to relate to a canvas
         * May be moved in the future
         */
        ActionStack *actions;

    public:
        Canvas(int width, int height);

        int width, height;

        ActionStack *get_actions();
        Layer *get_active_layer();
        Layer &get_preview_buffer();

        /** Composes all layers into a single FrameBuffer */
        FrameBuffer compose();

        void resize(int width, int height);

        void add_layer();
        void remove_layer(int index);
        void set_layer(int index);
};

#endif
