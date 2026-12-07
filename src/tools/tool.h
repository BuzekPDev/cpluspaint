#ifndef TOOL_H
#define TOOL_H

#include <memory>
#include <vector>
#include "../actions/action.h"

class Tool {
    private:

    public:
        virtual ~Tool() = default;
        virtual void begin(int x, int y) = 0;
        virtual void update(int x, int y) = 0;
        virtual Action *finish(int x, int y) = 0;
        virtual void cancel(int x, int y) = 0;
};

class Toolbelt {
  private:
    std::vector<std::unique_ptr<Tool>> tools;
    int cursor = -1;

  public:
    Toolbelt();

    /**
     * Returns the tool id
     */
    int register_tool(Tool *tool);

    Tool *get_active_tool();
    void set_active_tool(int id);
};


class StatefulTool: public Tool {
    protected:
        Action *action = nullptr;

    public:
        virtual ~StatefulTool() = default;
        virtual void begin(int x, int y) = 0;
        virtual void update(int x, int y) = 0;
        Action *finish(int x, int y);
        void cancel(int x, int y);

        Action *get_state();
};

// class BrushTool: public StatefulTool {};

#endif
