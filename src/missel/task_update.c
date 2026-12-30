#include "selection_task.h"

extern void transformSelectionModel(SelectionNode *), projectSelectionBillboard(SelectionNode *), transformSelectionSprite(SelectionNode *);
extern void transformSelectionLine(SelectionNode *), transformSelectionRect(SelectionNode *);
extern void advanceSelectionModelGroup(SelectionGroup *), advanceSelectionSpriteGroup(SelectionGroup *), advanceSelectionLineGroup(SelectionGroup *);

#define NODE_AT(stride) ((SelectionNode *)((u8 *)nodes + i * (stride)))
void updateSelectionNode(unsigned i, SelectionNode *nodes) {
    switch (nodes->type) {
    case 0x2000000: transformSelectionModel(NODE_AT(76)); break;
    case 0x2000001: projectSelectionBillboard(NODE_AT(44)); break;
    case 0x2000002: transformSelectionSprite(NODE_AT(32)); break;
    case 0x2000003: transformSelectionLine(NODE_AT(28)); break;
    case 0x2000004: transformSelectionRect(NODE_AT(28)); break;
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
    case 0x1000001: UPDATE_GROUP(216, advanceSelectionModelGroup); break;
    case 0x1000002: UPDATE_GROUP(56, advanceSelectionSpriteGroup); break;
    case 0x1000003: UPDATE_GROUP(52, advanceSelectionLineGroup); break;
    }
}
volatile int gSelectionTaskCount;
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
