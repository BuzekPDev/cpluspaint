#ifndef INPUT_H
#define INPUT_H

#include "../state/state.h"
#include "../actions/action-stack.h"
#include "../canvas/canvas.h"
#include <vector>

class Input {
    private:
        State *state;
        ActionStack *actions;
        Canvas *canvas;

    public:
        Input(State *state, ActionStack *actions, Canvas *canvas);

        void poll();
};

#endif
