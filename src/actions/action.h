#ifndef ACTION_H
#define ACTION_H

#include <vector>
#include "../helpers.hpp"

typedef struct {
    std::vector<Pixel> data;
    RGBA rgba;
} Action;

class ActionStack {
    private:
        Action *pending;
        std::vector<Action> actions;
        int cursor;

    public:
        bool begin();
        bool end();
        bool undo();
        bool redo();
};

#endif
