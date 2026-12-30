#include "selection_transform.h"

int gShopState, gShopExit, gShopPhase, gShopChoice;
extern void destroyMenuGroup(SelectionTask *);
extern void setSelectionFont(int, short, short, short, short, short, short, short, int, u8);
extern short drawSelectionDecimal(int, int, int, u16, u16);

#define OPEN_OFFER() \
    case 0: \
        g->position.x = task->state[0]; \
        g->position.y = task->state[1]; \
        task->visible = 0; \
        task->state[3] = 0; \
        task->flags++; \
        break; \
    case 1: \
        if (--task->state[3] < 0) task->flags++; \
        break; \
    case 2: \
        task->visible = 1; \
        g->scale.x = 0; \
        g->growth.x = 256; \
        task->flags++; \
        break; \
    case 3: \
        if (g->scale.x + g->growth.x >= 4096) { \
            g->scale.x = 4096; \
            g->growth.x = 0; \
            task->flags++; \
        } \
        break

#define OFFER_PRICE() \
    setSelectionFont(27, 64, 112, 12, 16, 320, 496, 4096, 0, 127); \
    drawSelectionDecimal((short)task->state[0] + 128, (short)task->state[1] + 73, task->state[2] * 100, 9, 0)
