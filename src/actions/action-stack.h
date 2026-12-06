#ifndef ACTION_STACK_H
#define ACTION_STACK_H

#include "action.h"
#include <memory>

class ActionStack {
private:
  std::unique_ptr<Action> *pending = NULL;
  std::vector<std::unique_ptr<Action>> actions;
  int cursor = -1;

public:
  ActionStack();

  bool begin();
  bool end();
  std::unique_ptr<Action> *get_pending();
  std::vector<std::unique_ptr<Action>> *all();

  bool undo(Canvas &canvas);
  bool redo();
};

#endif
