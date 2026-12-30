#include "selection_transform.h"

int gShopState, gShopPhase, gShopChoice, gShopLock, gShopWidgetIndex, gShopSlot, gShopSeekFrames;
extern volatile u16 gSelectionPadHeld[], gScorePortPressed[];
extern int gSelectionPadLock;
extern int gShopWidgetFlags[];
extern SelectionTask *gSelectionWidgets[];
extern short gShopSeekX[], gShopSeekY[];
extern void playSelectionSound(int, int), destroyMenuGroup(SelectionTask *);
extern void fillMapSteps(short *, int, int, int);

#define SEEK(dir) \
    gSelectionPadHeld[0] = 0; \
    gScorePortPressed[0] = 0; \
    gSelectionPadLock = 1; \
    playSelectionSound(0, dir); \
    moved = 1; \
    old = task->state[1]

void updateShopSeek(SelectionTask *task) {
    SelectionSpriteGroup *g = (SelectionSpriteGroup *)task->groups;
    SelectionSpriteGroup *target;
    int i, moved;
    register int old __asm__("$3"); /* FAKE(asm): preserve index across search */
    if (gShopState == 2) {
        destroyMenuGroup(task);
        return;
    }
    moved = 0;
    if (!gShopPhase) {
        task->visible = 0;
        return;
    }
    task->visible = 1;
    switch (task->flags) {
    case 0:
        if (gShopPhase < 3 && gShopPhase) {
            moved = 1;
            task->flags++;
            gShopSeekFrames = 0;
            for (i = 0; i < 32; i++) if (gShopWidgetFlags[i] == 127) break;
            if (i == 32) i = 0;
            task->state[0] = 0;
            task->state[1] = i;
        }
        break;
    case 1:
        if (gShopPhase < 3 && gShopPhase) {
            if (gShopPhase == 1 && (gScorePortPressed[0] & 0x820)) {
                playSelectionSound(0, 0);
                if (gShopWidgetFlags[task->state[0]] != 127) {
                    task->flags--;
                    break;
                }
            }
            gShopPhase = 1;
            if ((gScorePortPressed[0] & 0x8000) && gShopState != 4) {
                SEEK(1);
                    if (--task->state[1] <= 0) task->state[1] = 31;
                while (gShopWidgetFlags[task->state[1]] < 0) {
                    if (old == task->state[1]) {
                        task->state[1] = 0;
                        break;
                    }
                    if (--task->state[1] <= 0) task->state[1] = 31;
                }
            }
            if ((gScorePortPressed[0] & 0x2000) && gShopState != 4) {
                SEEK(2);
                    if (++task->state[1] >= 32) task->state[1] = 1;
                while (gShopWidgetFlags[task->state[1]] < 0) {
                    if (old == task->state[1]) {
                        task->state[1] = 0;
                        break;
                    }
                    if (++task->state[1] >= 32) task->state[1] = 1;
                }
            }
            if (gShopWidgetFlags[task->state[1]] == 127) gShopPhase = 2;
            if (gShopPhase == 2) {
                if (gScorePortPressed[0] & 0x5000) {
                    gShopChoice = !gShopChoice;
                    playSelectionSound(0, 0);
                }
                if (gShopLock) gShopChoice = 0;
                if (gScorePortPressed[0] & 0x820) {
                    gShopPhase = 3;
                    playSelectionSound(1, 0);
                }
            }
        }
        break;
    }
    if (task->state[0] == task->state[1] && !moved && !gShopSeekFrames) {
        target = (SelectionSpriteGroup *)gSelectionWidgets[task->state[0]]->groups;
        if (target->position.x + target->origin.x != g->position.x ||
            target->position.y + target->origin.y != g->position.y) moved = 1;
    }
    if (moved) {
        target = (SelectionSpriteGroup *)gSelectionWidgets[task->state[1]]->groups;
        fillMapSteps(gShopSeekX, 30, target->position.x + target->origin.x, g->position.x);
        fillMapSteps(gShopSeekY, 30, target->position.y + target->origin.y, g->position.y);
        gShopSeekFrames = 31;
    }
    if (gShopSeekFrames) {
        gShopSeekFrames--;
        g->position.x = gShopSeekX[gShopSeekFrames];
        g->position.y = gShopSeekY[gShopSeekFrames];
    } else task->state[0] = task->state[1];
    gShopSlot = gShopWidgetFlags[task->state[0]];
    gShopWidgetIndex = task->state[1];
}
