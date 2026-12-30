#include "selection_view.h"
#include "campaign.h"

extern volatile CampaignState *gSelectionState;
extern volatile unsigned short gSelectionPadHeld[], gScorePortPressed[];
extern int gSelectionPadLock;
extern volatile int gSelectionMusicRequest;
extern unsigned char gSelectionBackdrop[];
extern SelectionTransform gSelectionTransforms[];
extern void playSelectionSound(int, int);
typedef struct { int x, y, z, ax, ay, az; } HangarMotion;
extern HangarMotion gHangarMotion[];
int gHangarState, gHangarAction, gHangarIndex, gHangarDirection, gHangarChanged, gHangarProgress, gHangarPrevious;

#define CLEAR_INPUT() \
    gSelectionPadHeld[0] = 0; \
    gScorePortPressed[0] = 0; \
    gSelectionPadLock = 1
#define MOVE_VIEW(op) \
    gSelectionTransforms[0].position[0] op gHangarMotion[gHangarProgress].x; \
    gSelectionTransforms[0].position[1] op gHangarMotion[gHangarProgress].y; \
    gSelectionTransforms[0].position[2] op gHangarMotion[gHangarProgress].z; \
    gSelectionTransforms[0].angle[0] op gHangarMotion[gHangarProgress].ax; \
    gSelectionTransforms[0].angle[1] op gHangarMotion[gHangarProgress].ay; \
    gSelectionTransforms[0].angle[2] op gHangarMotion[gHangarProgress].az

int handleHangarInput(void) {
    gHangarChanged = 0;
    if (!gHangarProgress && (gSelectionPadHeld[0] & 0x8000) && !gHangarState) {
        CLEAR_INPUT();
        gHangarDirection = -1;
        gHangarIndex--;
        playSelectionSound(0, 1);
    }
    if (!gHangarProgress && (gSelectionPadHeld[0] & 0x2000) && !gHangarState) {
        CLEAR_INPUT();
        gHangarDirection = 1;
        gHangarIndex++;
        playSelectionSound(0, 2);
    }
    if (gHangarIndex < 0) {
        gHangarIndex = 0;
        gHangarDirection = 0;
        playSelectionSound(0, 4);
    }
    if (gHangarIndex >= gSelectionState->count) {
        gHangarIndex = gSelectionState->count - 1;
        gHangarDirection = 0;
        playSelectionSound(0, 4);
    }
    if (gHangarPrevious != gHangarIndex) {
        if (!gHangarProgress) {
            switch (gHangarDirection) {
            case 1: gHangarProgress = 0; break;
            case -1: gHangarProgress = 61; break;
            }
        } else {
            switch (gHangarDirection) {
            case 1: MOVE_VIEW(+=); break;
            case -1: MOVE_VIEW(-=); break;
            }
        }
        gHangarProgress += gHangarDirection;
        if (gHangarProgress == 15) gHangarChanged = 1;
        if (gHangarProgress == 0 || gHangarProgress == 61) {
            gHangarProgress = 0;
            gHangarDirection = 0;
            gHangarPrevious = gHangarIndex;
        }
    }
    if ((gScorePortPressed[0] & 0x820) && !gHangarProgress && !gHangarAction) {
        CLEAR_INPUT();
        playSelectionSound(1, 0);
        gHangarAction = 1;
        gHangarState = 1;
        gSelectionState->index = gHangarIndex;
        gSelectionState->field120 = gSelectionState->ids[gHangarIndex];
        gSelectionMusicRequest = 8;
    }
    if (gScorePortPressed[0] & 0x50) {
        CLEAR_INPUT();
        gHangarAction = 2;
        gHangarState = 2;
        gSelectionState->index = gHangarIndex;
        playSelectionSound(4, 0);
    }
    if (gHangarState == 1) gSelectionTransforms[0].position[1] -= 2;
    if (gHangarState == 2) {
        gSelectionBackdrop[0] = 4;
        gSelectionBackdrop[1] = 56;
        gSelectionBackdrop[2] = 72;
        return gHangarAction;
    }
    return 0;
}
