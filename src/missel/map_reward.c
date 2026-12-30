#include "selection_transform.h"

int gMapPhase, gMapTargetChanged;
volatile int *gMapSource, *gMapTarget;
extern void destroyMenuGroup(SelectionTask *);
extern void setSelectionFont(int, short, short, short, short, short, short, short, int, u8);
extern short drawSelectionDecimal(int, int, int, u16, u16);

void updateMapReward(SelectionTask *task) {
    SelectionSpriteGroup *g = (SelectionSpriteGroup *)task->groups;
    if (gMapTargetChanged || *gMapTarget == *gMapSource || gMapPhase == 2) {
        destroyMenuGroup(task);
        return;
    }
    if (gMapPhase == 1) g->velocity.x = -8;
    switch (task->flags) {
    case 0:
        g->position.x = task->state[0];
        g->position.y = task->state[1];
        task->visible = 0;
        task->state[3] = 16;
        task->flags++;
        break;
    case 1:
        if (--task->state[3] < 0) task->flags++;
        break;
    case 2:
        task->visible = 1;
        g->scale.x = 0;
        g->growth.x = 256;
        task->flags++;
        break;
    case 3:
        if (g->scale.x + g->growth.x >= 4096) {
            g->scale.x = 4096;
            g->growth.x = 0;
            task->flags++;
        }
        break;
    case 4:
        if (gMapPhase != 1) {
            setSelectionFont(27, 64, 112, 12, 16, 320, 496, 4096, 0, 127);
            drawSelectionDecimal(task->state[0] + 128, task->state[1] + 72, task->state[2] * 100, 9, 0);
        }
        break;
    }
}
