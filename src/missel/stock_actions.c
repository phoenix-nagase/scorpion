#include "selection_transform.h"
#include "../tittle/title_sprite.h"

extern void destroyMenuGroup(SelectionTask *);
int gStockAction, gStockState, gStockIndex;
extern unsigned gSelectionFrames;
#include "stock.h"
typedef struct { int head[2]; MissionPoint point; int data[2]; TitleSprite *sprite; } NavArrow;
#define TINT(c) { node->sprite->r = c; node->sprite->g = c; node->sprite->b = c; }
#define PULSE() { \
    unsigned phase = gSelectionFrames * 6; \
    u8 color; \
    __asm__("" : "=r"(phase) : "0"(phase)); /* FAKE(asm): preserve pulse phase */ \
    if ((phase & 255) < 128) color = phase & 126; \
    else color = 128 - (phase & 127); \
    TINT(color); \
}


void updateStockArrows(SelectionTask *task) {
    NavArrow *node = (NavArrow *)task->groups->nodes;
    switch (task->flags) {
    case 0:
        task->flags++;
        if (!task->state[0]) {
            node->sprite->attr |= 0x800000;
            node->point.x -= 136;
        }
        break;
    case 1:
        switch (!task->state[0]) {
        case 0:
            if (gStockIndex == gStockLength - 1) task->visible = 0;
            else task->visible = 1;
            break;
        case 1:
            if (!gStockIndex) task->visible = 0;
            else task->visible = 1;
            break;
        }
        break;
    }
    TINT(64);
    if (gStockAction == 2) PULSE();
    if (gStockState == 1) destroyMenuGroup(task);
    if (gStockState == 2) destroyMenuGroup(task);
}

void updateStockActions(SelectionTask *task) {
    NavArrow *node;
    if (gStockState == 1 || gStockState == 2) {
        destroyMenuGroup(task);
        return;
    }
    node = (NavArrow *)task->groups->nodes;
    TINT(64);
    task->visible = 1;
    switch (task->state[0]) {
    case 0:
        if (STOCK(gStockIndex).kind != 1 || gStockOwned == 1 || ({ __asm__(""); gSelectionState->progress[4] & 0x40000; }) /* FAKE(asm): load mode mask after branch */)
            task->visible = 0;
        if (gStockAction == 0) PULSE();
        break;
    case 1:
        if (STOCK(gStockIndex).kind != 2 || ({ __asm__(""); gSelectionState->progress[4] & 0x40000; }) /* FAKE(asm): load mode mask after branch */)
            task->visible = 0;
        if (gStockAction == 0) PULSE();
        if (STOCK(gStockIndex).kind == 2 && gSelectionState->progress[1] < STOCK(gStockIndex).price) TINT(10);
        break;
    case 2:
        if (gStockAction == 1) PULSE();
        break;
    }
}
