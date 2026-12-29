#include "selection_task.h"
#include "campaign.h"

extern CampaignState *gSelectionState;
extern SelectionTask *createMenuSpriteGroup(short, void *, int, void *);
extern u8 gMapLayer[], gMapComponents[], gMapCursorFrame[], gMapCursorParts[];
extern int gMapMissionIds[];
typedef struct { u16 field; u8 pad[34]; } MapRecord;
extern MapRecord gMapRecords[];
short gMapCallbackAE0, gMapCallbackB44, gMapSiteIndex;
int gMapChoiceStep, gMapPhase, gMapAction;
volatile int *gMapSource, *gMapTarget;
SelectionTask *gMapBody, *gMapCursorTask;

int updateMapChoice(void) {
    switch (gMapChoiceStep) {
    case 0:
        gMapChoiceStep++;
        gMapSiteIndex = gMapRecords[*gMapSource].field;
        gMapBody = createMenuSpriteGroup(gMapCallbackAE0, gMapLayer, 4, gMapComponents);
        gMapCursorTask = createMenuSpriteGroup(gMapCallbackB44, gMapCursorFrame, 1, gMapCursorParts);
        gMapCursorTask->priority = 2;
        break;
    case 1:
        gMapChoiceStep = 2;
        break;
    case 2:
        if (gMapPhase == 2) gMapChoiceStep++;
        break;
    case 3:
        gMapChoiceStep = 0;
        gSelectionState->field118 = gMapMissionIds[*gMapTarget];
        __asm__(""); /* FAKE(asm): commit the mission before the flag */
        gSelectionState->field14C = 0;
        if (*gMapTarget == 8 && gSelectionState->flags[5]) gSelectionState->field14C = 1;
        if (*gMapTarget == 9 && gSelectionState->flags[7]) gSelectionState->field14C = 1;
        if (*gMapTarget == 12 && gSelectionState->flags[10]) gSelectionState->field14C = 1;
        if (*gMapTarget == 13 && gSelectionState->flags[6]) gSelectionState->field14C = 1;
        if (*gMapTarget == 15 && gSelectionState->flags[12]) gSelectionState->field14C = 1;
        switch (gMapAction) {
        case 0: return 1;
        case 1: return 2;
        case 2: return 3;
        case 3: return 4;
        case 4: return 5;
        case 5: return 6;
        }
        break;
    }
    return 0;
}
