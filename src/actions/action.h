#ifndef ACTION_H
#define ACTION_H

#include "../helpers.h"
#include "../canvas/layer.h"
#include <memory>
#include <type_traits> // or <type_traits> for C++17
#include <vector>

class Canvas;

class Action {
public:
  virtual ~Action() = default;
  virtual void execute(Canvas &canvas) = 0;
  virtual void undo(Canvas &canvas) = 0;
};

class DrawAction : public Action {
public:
  std::vector<Pixel> data;
  RGBA rgba = { 255, 0, 0, 255};

  void execute(Canvas &canvas);
  void undo(Canvas &canvas);
  void stage(Canvas &canvas);
};

#endif
