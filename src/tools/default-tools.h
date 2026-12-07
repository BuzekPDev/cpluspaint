#ifndef DEFAULT_TOOLS_H
#define DEFAULT_TOOLS_H

#include "tool.h"

class BrushTool: public StatefulTool {
    public:
        BrushTool();
        void begin(int x, int y);
        void update(int x, int y);
};


#endif
