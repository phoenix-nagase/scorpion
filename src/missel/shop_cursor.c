#include "selection_transform.h"

int gShopState;
extern unsigned gSelectionFrames;
extern void destroyMenuGroup(SelectionTask *);

void spinShopCursor(SelectionTask *task) {
    SelectionSpriteGroup *g, *parent;
    if (gShopState == 2) {
        destroyMenuGroup(task);
        return;
    }
    g = (SelectionSpriteGroup *)task->groups;
    parent = (SelectionSpriteGroup *)task->state[3];
    g->position = parent->position;
    g->position.x += parent->origin.x;
    g->position.y += parent->origin.y;
    switch (task->flags) {
    case 0:
        g->growth.x = 256;
        g->growth.y = 256;
        g->scale.x = 0;
        g->scale.y = 0;
        g->spin = 0x7800;
        task->flags++;
        break;
    case 1:
        if (g->spin + g->rotation >= 270 * 4096) {
            g->growth.x = -256;
            g->growth.y = -256;
            task->flags++;
        }
        break;
    case 2:
        if (g->scale.x + g->growth.x <= 4096) {
            g->scale.x = 4096;
            g->scale.y = 4096;
            g->growth.x = 0;
            g->growth.y = 0;
        }
        if (g->spin + g->rotation >= 360 * 4096) {
            g->rotation = 0;
            g->spin = 0;
        }
        if (!g->spin && !g->growth.x) task->flags++;
        break;
    case 3:
        if ((gSelectionFrames & 3) < 2) task->visible = 1;
        else task->visible = 0;
        break;
    }
}

SelectionTask *gShopPartner;
extern unsigned short gSelectionPadHeld[];

void adjustShopSprite(SelectionTask *task) {
    SelectionSpriteGroup *g = (SelectionSpriteGroup *)task->groups;
    SelectionSpriteGroup *other = (SelectionSpriteGroup *)gShopPartner->groups;
    if (gSelectionPadHeld[1] & 0x1000) g->position.y--;
    if (gSelectionPadHeld[1] & 0x4000) g->position.y++;
    if (gSelectionPadHeld[1] & 0x8000) g->position.x--;
    if (gSelectionPadHeld[1] & 0x2000) g->position.x++;
    if (gSelectionPadHeld[0] & 0x1000) other->position.y--;
    if (gSelectionPadHeld[0] & 0x4000) other->position.y++;
    if (gSelectionPadHeld[1] & 0x80) g->scale.x += 32;
    if (gSelectionPadHeld[1] & 0x20) g->scale.x -= 32;
    if (gSelectionPadHeld[1] & 0x10) g->scale.y += 32;
    if (gSelectionPadHeld[1] & 0x40) g->scale.y -= 32;
    if (gSelectionPadHeld[1] & 8) g->rotation += 2048;
    if (gSelectionPadHeld[1] & 2) g->rotation -= 2048;
    if (gShopState == 2) destroyMenuGroup(task);
}
