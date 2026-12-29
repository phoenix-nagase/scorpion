#include "selection_transform.h"
#include "../tittle/title_sprite.h"

int gShopPhase, gShopChoice, gShopState, gShopExit, gShopLock;
extern unsigned gSelectionFrames;
extern void destroyMenuGroup(SelectionTask *);

void checkShopOverlay(SelectionTask *task) {
    if (gShopPhase != 3 || !gShopChoice || gShopState == 2 || gShopExit) destroyMenuGroup(task);
}

#define SHRINK() \
    if (gShopState == 4) { g->growth.x = -128; g->growth.y = -128; } \
    if (g->scale.x + g->growth.x < 0) { g->scale.x = 0; g->growth.x = 0; } \
    if (g->scale.y + g->growth.y < 0) { g->scale.y = 0; g->growth.y = 0; }

void updateShopHint(SelectionTask *task) {
    SelectionSpriteGroup *g;
    TitleSprite *sprite;
    if (gShopState == 2) {
        destroyMenuGroup(task);
        return;
    }
    g = (SelectionSpriteGroup *)task->groups;
    if (gShopPhase == 3 && gShopChoice) {
        task->visible = 1;
        sprite = (TitleSprite *)g->base.nodes->data[2];
        sprite->cx = 256;
        sprite->cy = 503;
    } else task->visible = 0;
    SHRINK();
}

void updateShopShade(SelectionTask *task) {
    SelectionSpriteGroup *g;
    TitleSprite *sprite;
    if (gShopState == 2) {
        destroyMenuGroup(task);
        return;
    }
    if (gShopPhase >= 2) {
        g = (SelectionSpriteGroup *)task->groups;
        task->visible = 1;
        sprite = (TitleSprite *)g->base.nodes->data[2];
        sprite->cx = 320;
        sprite->cy = 507;
        sprite->r = 60;
        sprite->g = 60;
        sprite->b = 60;
    } else task->visible = 0;
    SHRINK();
}

#define COLOR(value) sprite->r = value; sprite->g = value; sprite->b = value

void updateShopChoices(SelectionTask *task) {
    SelectionNode *node;
    TitleSprite *sprite;
    u8 color; unsigned phase;
    if (gShopState == 2 || gShopState == 4) {
        destroyMenuGroup(task);
        return;
    }
    if (gShopPhase >= 2) {
        task->visible = 1;
        node = task->groups->nodes;
        sprite = (TitleSprite *)node->data[2];
        if (!gShopLock) {
            COLOR(70);
            sprite++;
            COLOR(70);
            sprite = (TitleSprite *)node->data[2];
            if (!gShopChoice) sprite++;
        }
        if (gShopPhase == 2) {
            phase = gSelectionFrames * 6;
            __asm__("" : "=r"(phase) : "0"(phase)); /* FAKE(asm): retain full pulse phase before masking */
            if ((phase & 255) < 128) color = phase & 126;
            else color = 128 - (phase & 127);
        } else color = 127;
        COLOR(color);
    } else task->visible = 0;
}
