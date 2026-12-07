#ifndef INPUT_H
#define INPUT_H

#include "../state/state.h"
#include "../actions/action-stack.h"
#include "../canvas/canvas.h"
#include "../tools/tool.h"
#include <vector>

class Input {
    private:
        State *state;
        Canvas *canvas;
        Toolbelt *toolbelt;

    public:
        Input(State *state, Canvas *canvas, Toolbelt *toolbelt);

        void poll();
};

#endif
