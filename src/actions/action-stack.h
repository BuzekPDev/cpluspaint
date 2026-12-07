#ifndef ACTION_STACK_H
#define ACTION_STACK_H

#include "action.h"
#include <memory>

class ActionStack {
private:
  Canvas &canvas;
  std::vector<std::unique_ptr<Action>> actions;
  int cursor = -1;
  int max = -1;

public:
  ActionStack(Canvas &canvas);

  bool push(Action *action);
  bool pop(Action *action);

  std::vector<std::unique_ptr<Action>> *all();
  Action *get();

  bool undo();
  bool redo();
};

#endif
