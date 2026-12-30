#include "selection_transform.h"

volatile int *gMapSource, *gMapTarget;
int gMapPhase, gMapSelection, gMapMenuLock;
short gMapOffsetX, gMapOffsetY;
extern short gMapPathX[], gMapPathY[];
SelectionTask *gSelectionMapCursor;
extern void fillMapSteps(short *, short, short, short);
extern int ratan2(int, int);
extern void destroyMenuGroup(SelectionTask *);
typedef struct { MissionPoint position; u8 fields[32]; } MapFocusSite;
extern MapFocusSite gSelectionMapSites[];

#define PATH(a,b) \
    fillMapSteps(gMapPathX, 30, gSelectionMapSites[a].position.x, gSelectionMapSites[b].position.x); \
    fillMapSteps(gMapPathY, 30, gSelectionMapSites[a].position.y, gSelectionMapSites[b].position.y)

void updateMapFlight(SelectionTask *task) {
    SelectionSpriteGroup *g = (SelectionSpriteGroup *)task->groups;
    SelectionSpriteGroup *target;
    switch (task->flags) {
    case 0:
        task->flags++;
        g->position.x = gMapOffsetX + gSelectionMapSites[*gMapSource].position.x;
        g->position.y = gMapOffsetY + gSelectionMapSites[*gMapSource].position.y;
        g->rotation = -90 * 4096;
        task->state[0] = *gMapSource;
        break;
    case 1:
        if (gMapSelection && task->state[0] != *gMapTarget) {
            task->flags++;
            task->state[2] = gMapSelection;
            switch (gMapSelection) {
            case 1: PATH(*gMapSource, *gMapTarget); break;
            case 2: PATH(task->state[0], *gMapSource); break;
            }
            gMapMenuLock = 1;
        }
        g->position.x = gMapOffsetX + gSelectionMapSites[task->state[0]].position.x;
        g->position.y = gMapOffsetY + gSelectionMapSites[task->state[0]].position.y;
        task->state[0] = *gMapSource;
        task->state[1] = *gMapTarget;
        break;
    case 2:
        if (gMapPhase == 2) break;
        g->spin = 0;
        if (gMapMenuLock >= 32) {
            if (task->state[2] == 2) {
                task->flags = 1;
                gMapMenuLock = 0;
            } else {
                gMapMenuLock = 30;
                gMapPhase = 1;
            }
        } else {
            g->position.x = gMapOffsetX + gMapPathX[gMapMenuLock - 1];
            g->position.y = gMapOffsetY + gMapPathY[gMapMenuLock - 1];
            gMapMenuLock++;
        }
        break;
    }
    if (*gMapTarget != *gMapSource) {
        target = (SelectionSpriteGroup *)gSelectionMapCursor->groups;
        task->state[3] = 90 * 4096 - ratan2(target->position.x - g->position.x, target->position.y - g->position.y) * 360;
        if (task->state[3] < 0) task->state[3] += 360 * 4096;
        if (__builtin_abs(g->rotation - task->state[3]) / 4096 <= 180) {
            if (g->rotation > task->state[3]) g->spin = -5 * 4096;
            else g->spin = 5 * 4096;
        } else {
            if (g->rotation < task->state[3]) g->spin = -5 * 4096;
            else g->spin = 5 * 4096;
        }
    }
    if (g->rotation < 0) g->rotation += 360 * 4096;
    if (g->rotation >= 360 * 4096) g->rotation %= 360 * 4096;
    if (__builtin_abs(g->rotation + g->spin - task->state[3]) <= 5 * 4096) {
        g->spin = 0;
        g->rotation = task->state[3];
    }
    if (gMapPhase == 1 || gMapPhase == 2) {
        gMapMenuLock = 0;
        destroyMenuGroup(task);
    }
}
