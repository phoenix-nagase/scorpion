#include "selection_transform.h"
#include "campaign.h"

extern CampaignState *gSelectionState;
extern unsigned gSelectionFrames;
int gHangarIndex, gHangarChanged, gHangarState;
short gHangarCallbackCC4;
extern int gHangarDepth[];
typedef struct { void *part; u8 alt, stats[7]; } HangarCard;
extern HangarCard gHangarCards[];
extern u8 gHangarPlate[], gHangarAltPlate[], gHangarAltSprite[];
extern void destroyMenuGroup(SelectionTask *);
extern SelectionTask *createMenuSpriteGroup(short, void *, unsigned, void *);
extern void resetSelectionStream(void);
extern int loadSelectionModel(int, int, unsigned);
#define PLANE gSelectionState->ids[gHangarIndex]

void updateHangarPlane(SelectionTask *task) {
    SelectionModelGroup *g = (SelectionModelGroup *)task->groups;
    SelectionTask *label;
    register int priority __asm__("$17"); /* FAKE(asm): hold the label priority */
    register int count __asm__("$6");
    if (gHangarChanged) task->flags = 0;
    switch (task->flags) {
    case 0:
        count = 1;
        __asm__("" : "=r"(count) : "0"(count)); /* FAKE(asm): set count on entry */
        task->flags++;
        g->position.x = gHangarIndex << 10;
        g->position.z = gHangarDepth[PLANE];
        g->position.y = -40;
        task->visible = 0;
        priority = 20;
        label = createMenuSpriteGroup(gHangarCallbackCC4, gHangarPlate, count, gHangarCards[PLANE].part);
        label->priority = priority;
        if (gHangarCards[PLANE].alt) {
            label = createMenuSpriteGroup(gHangarCallbackCC4, gHangarAltPlate, 1, gHangarAltSprite);
            label->priority = priority;
        }
        resetSelectionStream();
        /* fall through */
    case 1:
        task->flags += loadSelectionModel(((volatile CampaignState *)gSelectionState)->ids[gHangarIndex], ((unsigned)((volatile CampaignState *)gSelectionState)->progress[4] >> 21) & 1, 0x1800); /* FAKE(expr): read the layout after selecting the plane */
        break;
    case 2:
        task->visible = 1;
        if (gHangarState == 1) {
            task->state[0] = 0;
            task->flags++;
        }
        break;
    case 3:
        if (!(gSelectionFrames % 6)) g->velocity.z--;
        if (task->state[0]++ > 80) gHangarState = 2;
        break;
    }
    if (gHangarState == 2) destroyMenuGroup(task);
}
