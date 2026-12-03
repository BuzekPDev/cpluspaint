#ifndef STATE_H
#define STATE_H

#include "../actions/action.h"

typedef struct {
    bool is_running;
    bool is_pressed;
    Action *action;
} State;

#endif
