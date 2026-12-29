#include "campaign.h"

extern CampaignState *gSelectionState;
extern int gSelectionMusicRequest;
int gHangarStep, gHangarDelay, gHangarResult;
typedef struct { int id, field, price; } HangarItem;
extern HangarItem gHangarItems[];
extern void func_80038D30(void);
extern int func_800393B4(void);

int func_80039914(void) {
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
        func_80038D30();
        break;
    case 1:
        gHangarStep += func_800393B4();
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
