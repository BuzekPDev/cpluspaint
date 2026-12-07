#include "tool.h"
#include <memory>
#include "../actions/action.h"

Toolbelt::Toolbelt() {};

Tool *Toolbelt::get_active_tool() {
    auto &tool = this->tools[this->cursor];

    if (tool != nullptr) {
        return tool.get();
    }

    return nullptr;
}

void Toolbelt::set_active_tool(int id) {
    this->cursor = id;
}

int Toolbelt::register_tool(Tool *tool) {
    /**
     * make a smart pointer for the tool
     *
     * this transfers ownership of the tool to the smart pointer
     */
    std::unique_ptr<Tool> tool_ptr(tool);

    /**
     * move the tool to the tool vector
     */
    this->tools.emplace_back(std::move(tool_ptr));
    return tools.size();
}


Action *StatefulTool::finish(int x, int y) {
    if (this->action == nullptr) {
        return nullptr;
    }

    Action *finished = this->action;
    this->action = nullptr;

    return finished;
}


void StatefulTool::cancel(int x, int y) {
    delete this->action;
    this->action = nullptr;
}


Action *StatefulTool::get_state() {
    return this->action;
}
