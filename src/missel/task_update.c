#include "selection_task.h"

extern void func_80029FDC(SelectionNode *), func_8002A170(SelectionNode *), func_8002A268(SelectionNode *);
extern void func_8002A2D8(SelectionNode *), func_8002A3AC(SelectionNode *);
extern void func_8002A4FC(SelectionGroup *), func_8002A570(SelectionGroup *), func_8002A728(SelectionGroup *);

#define NODE_AT(stride) ((SelectionNode *)((u8 *)nodes + i * (stride)))
void updateSelectionNode(unsigned i, SelectionNode *nodes) {
    switch (nodes->type) {
    case 0x2000000: func_80029FDC(NODE_AT(76)); break;
    case 0x2000001: func_8002A170(NODE_AT(44)); break;
    case 0x2000002: func_8002A268(NODE_AT(32)); break;
    case 0x2000003: func_8002A2D8(NODE_AT(28)); break;
    case 0x2000004: func_8002A3AC(NODE_AT(28)); break;
    }
}

#define UPDATE_GROUP(stride, update) { \
    SelectionGroup *g = (SelectionGroup *)((u8 *)groups + index * (stride)); \
    unsigned n, i; \
    SelectionNode *nodes; \
    update(g); \
    n = g->count; \
    nodes = g->nodes; \
    for (i = 0; i < n; i++) updateSelectionNode(i, nodes); \
}

void updateSelectionGroup(unsigned index, SelectionGroup *groups) {
    switch (groups->type) {
    case 0x1000000: break;
    case 0x1000001: UPDATE_GROUP(216, func_8002A4FC); break;
    case 0x1000002: UPDATE_GROUP(56, func_8002A570); break;
    case 0x1000003: UPDATE_GROUP(52, func_8002A728); break;
    }
}
extern volatile int gSelectionTaskCount;
extern SelectionTask *gSelectionTaskList[];

void updateSelectionTask(SelectionTask *task) {
    unsigned i, n = task->count;
    for (i = 0; i < n; i++) updateSelectionGroup(i, task->groups);
}

void updateActiveTasks(void) {
    unsigned i;
    for (i = 0; i < gSelectionTaskCount; i++) {
        SelectionTask *task = gSelectionTaskList[i];
        if (task->active && gMenuContainerUsed[task->index]) updateSelectionTask(task);
    }
}
