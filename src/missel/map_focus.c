#include "selection_transform.h"

int gMapPhase, gMapRouteDirty;
short gMapOffsetX, gMapOffsetY;
volatile int *gMapTarget;
extern unsigned gSelectionFrames;
extern u8 gMapVisibleSites[], gMapVisibleLinks[], gSelectionMapLinkStatus[];
extern void destroyMenuGroup(SelectionTask *);

#include "../tittle/title_sprite.h"
int gMapSelection;
extern u8 gSelectionMapSiteStatus[];
typedef struct { MissionPoint position; u8 fields[32]; } MapFocusSite;
extern MapFocusSite gSelectionMapSites[];
typedef struct { int data[5]; TitleSprite *sprite; } FocusNode;

void updateMapFocus(SelectionTask *task) {
    SelectionSpriteGroup *g = (SelectionSpriteGroup *)task->groups;
    FocusNode *node = (FocusNode *)g->base.nodes;
    u8 color;
    if (!gMapPhase) {
        task->visible = 1;
        color = (gSelectionFrames * 4) & 124;
        node->sprite->r = color;
        node->sprite->g = color;
        node->sprite->b = color;
    } else task->visible = 0;
    if (*gMapTarget != task->state[2]) task->state[0] = 0;
    if (gSelectionMapSiteStatus[*gMapTarget] == 3 || gSelectionMapSiteStatus[*gMapTarget] == 4) {
        if (!task->state[0]) task->state[0] = 1;
    } else task->state[0] = 0;
    g->position.x = gMapOffsetX + gSelectionMapSites[*gMapTarget].position.x;
    g->position.y = gMapOffsetY + gSelectionMapSites[*gMapTarget].position.y;
    if (task->state[0] >= 8) task->state[0] = 8;
    if (task->state[0]) {
        switch (task->state[1]) {
        case 0: g->origin.x = -task->state[0]; g->origin.y = -task->state[0]; break;
        case 1: g->origin.x = task->state[0]; g->origin.y = -task->state[0]; break;
        case 2: g->origin.x = -task->state[0]; g->origin.y = task->state[0]; break;
        case 3: g->origin.x = task->state[0]; g->origin.y = task->state[0]; break;
        }
        task->state[0]++;
    } else {
        g->origin.x = 0;
        g->origin.y = 0;
    }
    task->state[2] = *gMapTarget;
    if (gMapSelection == 1) {
        task->visible = 1;
        task->active = 0;
        destroyMenuGroup(task);
    }
    if (gMapPhase == 1 || gMapPhase == 2) destroyMenuGroup(task);
}
