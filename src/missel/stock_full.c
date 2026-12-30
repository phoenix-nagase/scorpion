#include "stock.h"
#include "selection_transform.h"

int gStockState;
extern void destroyMenuGroup(SelectionTask *);
extern unsigned gSelectionFrames;
extern void setSelectionFont(int, short, short, short, short, short, short, short, int, u8);
extern void drawSelectionString(int, int, char *);
extern char gStockFullMessage[];

void updateStockFull(SelectionTask *task) {
    SelectionLineGroup *g;
    u8 *rect;
    unsigned phase;
    u8 color;
    if (gStockState == 2) {
        destroyMenuGroup(task);
        return;
    }
    g = (SelectionLineGroup *)task->groups;
    rect = (u8 *)((SelectionRectNode *)task->groups->nodes)->shape;
    switch (task->flags) {
    case 0:
        task->state[0] = 17;
        task->state[1] = 67;
        task->state[2] = 87;
        task->flags++;
        /* fall through */
    case 1:
        if (gStockOwned == gStockLimit) {
            phase = gSelectionFrames * 6;
            __asm__("" : "=r"(phase) : "0"(phase)); /* FAKE(asm): preserve pulse phase */
            if ((phase & 255) < 128) color = phase & 126;
            else color = 128 - (phase & 127);
            rect[12] = (u8)task->state[0] * color / 128;
            rect[13] = (u8)task->state[1] * color / 128;
            rect[14] = (u8)task->state[2] * color / 128;
            setSelectionFont(27, 96, 144, 16, 16, 320, 496, 4096, 0, 127);
            drawSelectionString(g->start.x + 60, g->start.y + 6, gStockFullMessage);
        } else {
            rect[12] = task->state[0];
            rect[13] = task->state[1];
            rect[14] = task->state[2];
        }
        break;
    }
}
