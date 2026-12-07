#include "default-tools.h"

BrushTool::BrushTool() {};

void BrushTool::begin(int x, int y) {

  /**
   * Already has an active action
   */
  if (this->action != nullptr) {
    return;
  }

  this->action = std::move(new DrawAction());

  /** Immediately update as well */
  this->update(x, y);
};

void BrushTool::update(int x, int y) {
  /**
   * No active action
   */
  if (this->action == nullptr) {
    return;
  }

  if (auto *draw_action = static_cast<DrawAction *>(this->action)) {
     draw_action->data.push_back({x, y});
   }

  // this->action->data.push_back({x, y});
}
