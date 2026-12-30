#include "campaign.h"

extern CampaignState *gSelectionState;
extern int gSelectionMusicRequest;
int gHangarStep, gHangarDelay, gHangarResult;
typedef struct { int id, field, price; } HangarItem;
extern HangarItem gHangarItems[];
extern void initHangar(void);
extern int handleHangarInput(void);

int stepHangar(void) {
    if (gHangarResult) {
        int result = gHangarResult;
        if (!gHangarDelay) gHangarDelay = 8;
        if (--gHangarDelay) return 0;
        gHangarResult = 0;
        gHangarDelay = 0;
        return result;
    }
    switch (gHangarStep) {
    case 0:
        gHangarStep++;
        initHangar();
        break;
    case 1:
        gHangarStep += handleHangarInput();
        break;
    case 2:
        gHangarStep = 0;
        if (gSelectionState->field128 != -1) {
            gSelectionState->progress[1] -= gHangarItems[gSelectionState->otherIds[gSelectionState->otherIndex]].price;
            __asm__(""); /* FAKE(asm): separate purchase and assignment */
            gSelectionState->field128 = gHangarItems[gSelectionState->otherIds[gSelectionState->otherIndex]].id;
        }
        gHangarResult = 1;
        gSelectionMusicRequest = 5;
        break;
    case 3:
        gHangarResult = -1;
        gHangarStep = 0;
        gSelectionMusicRequest = 5;
        break;
    }
    return 0;
}
