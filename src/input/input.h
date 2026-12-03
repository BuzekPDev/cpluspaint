#ifndef INPUT_H
#define INPUT_H

#include "../state/state.h"
#include <vector>

class Input {
    private:
        State *state;
        // ActionStack actions;
        std::vector<Pixel> *pixels;

    public:
        Input(State *state, std::vector<Pixel> *pixels);

        void poll();
};

#endif
