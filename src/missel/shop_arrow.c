#include "selection_transform.h"
#include "../tittle/title_sprite.h"

int gShopPhase, gShopChoice, gShopState, gShopExit, gShopPage, gShopPages;
extern unsigned gSelectionFrames;
extern int *gSelectionState;
extern void destroyMenuGroup(SelectionTask *);
typedef struct { int data[5]; TitleSprite *sprite; } ShopArrow;

void updateShopArrow(SelectionTask *task) {
    SelectionSpriteGroup *g = (SelectionSpriteGroup *)task->groups;
    TitleSprite *sprite = ((ShopArrow *)g->base.nodes)->sprite;
    unsigned phase;
    u8 color;
    if (gShopPhase == 3 && gShopChoice) {
        task->visible = 1;
        phase = gSelectionFrames * 6;
        __asm__("" : "=r"(phase) : "0"(phase)); /* FAKE(asm): retain full pulse phase before masking */
        if ((phase & 255) < 128) color = phase & 126;
        else color = 128 - (phase & 127);
        sprite->r = color;
        sprite->g = color;
        sprite->b = color;
        switch (task->flags) {
        case 0:
            g->position.x = task->state[0];
            g->position.y = task->state[1];
            task->flags++;
            /* fall through */
        case 1:
            switch (task->state[2]) {
            case 0:
                g->origin.x = 44;
                g->origin.y = 12;
                if (gSelectionState[0x16C/4] >= gSelectionState[0x168/4] - 1) task->visible = 0;
                break;
            case 1:
                g->origin.x = -4;
                g->origin.y = 12;
                sprite->attr |= 0x800000;
                if (!gSelectionState[0x16C/4]) task->visible = 0;
                break;
            case 2:
                g->origin.x = 148;
                g->origin.y = 0;
                if (!gShopPage) task->visible = 0;
                break;
            case 3:
                g->origin.x = 148;
                g->origin.y = 40;
                sprite->attr |= 0x400000;
                if (gShopPage >= gShopPages - 1) task->visible = 0;
                break;
            }
        }
    } else destroyMenuGroup(task);
    if (gShopState == 2 || gShopState == 4 || gShopExit) destroyMenuGroup(task);
}
