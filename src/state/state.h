#ifndef STATE_H
#define STATE_H

#include "../actions/action.h"

typedef struct {
    bool is_running;
    bool is_pressed;
    Action *action;
} State;

class Program {
    private:

    public:
        Program();
        bool is_running;

        void start();
        void stop();
};

#endif
