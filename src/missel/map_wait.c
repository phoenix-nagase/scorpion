#include "selection_transform.h"

int gMapPhase;
extern unsigned short gSelectionPadHeld[];
extern int gSelectionNewWingmen, gSelectionNewAircraft, gSelectionFrames;
extern void destroyMenuGroup(SelectionTask *);

void updateMapPopup(SelectionTask *task) {
    SelectionSpriteGroup *g = (SelectionSpriteGroup *)task->groups;
    switch (task->flags) {
    case 0:
        task->state[0] = 0;
        task->flags++;
        /* fall through */
    case 1:
        if (task->state[0]++ > 120) task->flags++;
        break;
    case 2:
        {
            unsigned short *pad = gSelectionPadHeld;
            __asm__("" : "=r"(pad) : "0"(pad)); /* FAKE(asm): materialize controller address */
            if (*pad) task->flags++;
        }
        break;
    case 3:
        g->growth.x = -256;
        g->growth.y = -256;
        if (g->scale.x <= 256) {
            destroyMenuGroup(task);
            gSelectionNewWingmen = 0;
            gSelectionNewAircraft = 0;
            return;
        }
        break;
    }
    if (gMapPhase == 1 || gMapPhase == 2) {
        destroyMenuGroup(task);
        gSelectionNewWingmen = 0;
        gSelectionNewAircraft = 0;
    }
}
