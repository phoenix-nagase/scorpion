#include "selection_task.h"

typedef struct {
    void *object;
    unsigned key;
    short flags, type;
    int extra;
} SelectionItem;

extern volatile int gSelectionObjectCount;
extern SelectionItem gSelectionItems[], *gSelectionItemList[];
extern volatile int gSelectionTaskCount;
extern SelectionTask *gSelectionTaskList[];
extern void sortMenuWords(SelectionItem **, int, int, int (*)(SelectionItem *, SelectionItem *));

int compareSelectionItems(SelectionItem *a, SelectionItem *b) {
    return a->key - b->key;
}

void sortSelectionItems(void) {
    if (gSelectionObjectCount >= 2) sortMenuWords(gSelectionItemList, 0, gSelectionObjectCount - 1, compareSelectionItems);
}

#define QUEUE_ITEM(kind, offset) \
    unsigned mid = group << 8; \
    unsigned key; \
    register unsigned itemType __asm__("$2"); /* FAKE(asm): keep the type in v0 */ \
    __asm__("" : "=r"(mid) : "0"(mid)); /* FAKE(asm): retain the type assignment */ \
    itemType = kind; \
    key = (layer << 16) | mid | node->layer; \
    gSelectionItems[gSelectionObjectCount].type = itemType; \
    gSelectionItems[gSelectionObjectCount].object = (void *)node->data[offset]; \
    gSelectionItems[gSelectionObjectCount].key = key; \
    gSelectionItems[gSelectionObjectCount].flags = node->flags

void queueSelectionModel(SelectionNode *node, u16 layer, u8 group) {
    unsigned mid = group << 8;
    unsigned key = (layer << 16) | mid | node->layer;
    gSelectionItems[gSelectionObjectCount].type = 0;
    gSelectionItems[gSelectionObjectCount].object = (void *)node->data[14];
    gSelectionItems[gSelectionObjectCount].key = key;
    gSelectionItems[gSelectionObjectCount].flags = node->flags;
}

void queueSelectionSprite(SelectionNode *node, u16 layer, u8 group) {
    QUEUE_ITEM(1, 0);
    gSelectionItems[gSelectionObjectCount].extra = node->data[1];
}

void queueSelectionFrame(SelectionNode *node, u16 layer, u8 group) {
    QUEUE_ITEM(1, 2);
    gSelectionItems[gSelectionObjectCount].extra = node->data[3];
}

void queueSelectionLine(SelectionNode *node, u16 layer, u8 group) {
    QUEUE_ITEM(2, 0);
    gSelectionItems[gSelectionObjectCount].extra = node->data[1];
}

void queueSelectionBox(SelectionNode *node, u16 layer, u8 group) {
    QUEUE_ITEM(3, 0);
    gSelectionItems[gSelectionObjectCount].extra = node->data[1];
}

#define NODE_AT(stride) ((SelectionNode *)((u8 *)nodes + i * (stride)))
void collectSelectionNode(unsigned i, SelectionNode *nodes, u16 layer, u8 group) {
    switch (nodes->type) {
    case 0x2000000: queueSelectionModel(NODE_AT(76), layer, group); break;
    case 0x2000001: queueSelectionSprite(NODE_AT(44), layer, group); break;
    case 0x2000002: queueSelectionFrame(NODE_AT(32), layer, group); break;
    case 0x2000003: queueSelectionLine(NODE_AT(28), layer, group); break;
    case 0x2000004: queueSelectionBox(NODE_AT(28), layer, group); break;
    }
    {
        int slot = gSelectionObjectCount;
        int item = gSelectionObjectCount;
        gSelectionObjectCount++;
        __asm__ volatile ("nop" : : "r"(slot * 4), "r"(item * 16) : "memory"); /* FAKE(asm): preserve the load delay */
        gSelectionItemList[slot] = &gSelectionItems[item];
    }
}

#define COLLECT_GROUP(stride) { \
    SelectionGroup *g = (SelectionGroup *)((u8 *)groups + index * (stride)); \
    unsigned n = g->count; \
    SelectionNode *nodes = g->nodes; \
    unsigned i; \
    for (i = 0; i < n; i++) collectSelectionNode(i, nodes, layer, g->layer); \
}

void collectSelectionGroup(unsigned index, SelectionGroup *groups, u16 layer) {
    switch (groups->type) {
    case 0x1000000: break;
    case 0x1000001: COLLECT_GROUP(216); break;
    case 0x1000002: COLLECT_GROUP(56); break;
    case 0x1000003: COLLECT_GROUP(52); break;
    }
}

void collectSelectionTask(SelectionTask *task) {
    unsigned i, n = task->count;
    for (i = 0; i < n; i++) collectSelectionGroup(i, task->groups, task->layer);
}

void collectSelectionItems(void) {
    unsigned i;
    for (i = 0; i < gSelectionTaskCount; i++) {
        SelectionTask *task = gSelectionTaskList[i];
        __asm__ volatile ("" : : "r"(i)); /* FAKE(asm): retain the loop index */
        if (task->visible && gMenuContainerUsed[task->index] && gMenuContainerFlags[task->index])
            collectSelectionTask(task);
        __asm__ volatile ("" : : "r"(&gSelectionTaskList[i]), "r"(i)); /* FAKE(asm): defer increment to the end of the loop */
    }
}
