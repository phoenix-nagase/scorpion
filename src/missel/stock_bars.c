#include "selection_transform.h"
#include "stock.h"
#include "../tittle/title_sprite.h"

extern CampaignState *gSelectionState;
int gStockIndex, gStockState;
typedef struct { void *part; u8 alt, stats[7]; } HangarCard;
typedef struct { int data[5]; TitleSprite *sprite; } HangarBar;
extern HangarCard gHangarCards[];
extern MissionPoint gHangarOffsets[];
extern void destroyMenuGroup(SelectionTask *);

void updateStockBars(SelectionTask *task) {
    SelectionSpriteGroup *g;
    HangarBar *node;
    short scale;
    u8 color;
    if (!STOCK(gStockIndex).kind) task->visible = 0;
    else task->visible = 1;
    g = (SelectionSpriteGroup *)task->groups;
    node = (HangarBar *)g->base.nodes;
    switch (task->flags) {
    case 0:
        task->flags++;
        g->position.x += gHangarOffsets[task->state[0]].x;
        g->position.y += gHangarOffsets[task->state[0]].y;
        break;
    case 1:
        scale = (5 - gHangarCards[STOCK(gStockIndex).id].stats[task->state[0]]) * 810;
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
    if (gStockState == 2) destroyMenuGroup(task);
}

int gStockChanged, gStockTimer;

void updateStockLabel(SelectionTask *task) {
    if (gStockState == 2 || gStockChanged) destroyMenuGroup(task);
}

void updateStockMark(SelectionTask *task) {
    if (gHangarCards[STOCK(gStockIndex).id].alt && STOCK(gStockIndex).kind) {
        if (!gStockTimer) task->visible = 1;
        else task->visible = 0;
        if (gStockState == 2 || gStockChanged) destroyMenuGroup(task);
    } else destroyMenuGroup(task);
}
