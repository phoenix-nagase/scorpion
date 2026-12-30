#include "selection_transform.h"
#include "campaign.h"
#include "../tittle/title_sprite.h"

extern CampaignState *gSelectionState;
int gHangarIndex, gHangarState;
typedef struct { void *part; u8 alt, stats[7]; } HangarCard;
typedef struct { int data[5]; TitleSprite *sprite; } HangarBar;
extern HangarCard gHangarCards[];
extern MissionPoint gHangarOffsets[];
extern void destroyMenuGroup(SelectionTask *);

void updateHangarBars(SelectionTask *task) {
    SelectionSpriteGroup *g = (SelectionSpriteGroup *)task->groups;
    HangarBar *node = (HangarBar *)g->base.nodes;
    short scale;
    u8 color;
    switch (task->flags) {
    case 0:
        task->flags++;
        g->position.x += gHangarOffsets[task->state[0]].x;
        g->position.y += gHangarOffsets[task->state[0]].y;
        break;
    case 1:
        scale = (5 - gHangarCards[gSelectionState->ids[gHangarIndex]].stats[task->state[0]]) * 810;
        if (g->scale.x < scale) {
            g->growth.x = 32;
            g->growth.y = 32;
        }
        if (g->scale.x > scale) {
            g->growth.x = -32;
            g->growth.y = -32;
        }
        if (__builtin_abs(g->scale.x - scale) < 8) {
            g->growth.x = 0;
            g->growth.y = 0;
            g->scale.x = scale;
            g->scale.y = scale;
        }
        color = (g->scale.x + g->growth.x) / 32 + 32;
        node->sprite->r = color;
        node->sprite->g = color;
        node->sprite->b = color;
        break;
    }
    if (gHangarState == 2) destroyMenuGroup(task);
}
