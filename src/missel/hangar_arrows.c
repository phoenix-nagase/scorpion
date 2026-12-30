#include "selection_transform.h"
#include "../tittle/title_sprite.h"

extern void destroyMenuGroup(SelectionTask *);
int gHangarChanged, gHangarState, gHangarIndex;
extern unsigned gSelectionFrames;
extern int *gSelectionState;
typedef struct { int head[2]; MissionPoint point; int data[2]; TitleSprite *sprite; } NavArrow;

void removeStaleHangarGroup(SelectionTask *task) {
    if (gHangarChanged || gHangarState == 2) destroyMenuGroup(task);
}

void updateHangarArrow(SelectionTask *task) {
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
            if (gHangarIndex == gSelectionState[0x150 / 4] - 1) task->visible = 0;
            else task->visible = 1;
            break;
        case 1:
            if (!gHangarIndex) task->visible = 0;
            else task->visible = 1;
            break;
        }
        break;
    }
    if (gSelectionFrames % 54 + 1 < 27) task->visible = 0;
    if (gHangarState == 1) destroyMenuGroup(task);
    if (gHangarState == 2) destroyMenuGroup(task);
}
