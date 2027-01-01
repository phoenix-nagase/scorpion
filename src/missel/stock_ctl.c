#include "stock.h"
#include "selection_transform.h"
extern int gShopLastPhase, gShopLastSlot, gStockLastConfirm, gStockLastAction;
int gStockTimer, gStockIndex, gStockConfirm, gStockAction, gStockChanged, gStockState;
int gStockDirection, gStockPreviousAction, gStockMenuResult, gStockLastIndex, gStockMotion;
extern volatile u16 gSelectionPadHeld[], gScorePortPressed[];
extern int gSelectionPadLock;
extern int tradeSelectionStock(int);
extern void playSelectionSound(int,int);
extern u8 gSelectionBackdrop[];
extern struct { SelectionVector p, v; SelectionAngles a; } gSelectionTransforms[];
extern int gStockSteps[][6], gStockPreviewSteps[][6];

#define MOVE(op, steps, t) \
    gSelectionTransforms[0].p.x op steps[t][0]; \
    gSelectionTransforms[0].p.y op steps[t][1]; \
    gSelectionTransforms[0].p.z op steps[t][2]; \
    gSelectionTransforms[0].a.x op steps[t][3]; \
    gSelectionTransforms[0].a.y op steps[t][4]; \
    gSelectionTransforms[0].a.z op steps[t][5]

#define SKIP() \
    if (!gStockAction) { \
        if (gScorePortPressed[0] & 0x1000) gStockAction = 2; \
        else gStockAction = 1; \
    }
#define ITEM STOCK(gStockIndex)
int handleStockInput(void) {
    gStockChanged = 0;
    gShopLastPhase = gStockTimer;
    gShopLastSlot = gStockIndex;
    gStockLastConfirm = gStockConfirm;
    gStockLastAction = gStockAction;
    if (!gStockTimer && (gSelectionPadHeld[0] & 0x8000) && !gStockState && gStockAction == 2) {
        gStockIndex--;
        gStockDirection = -1;
        playSelectionSound(0, 1);
        gScorePortPressed[0] = 0;
        gSelectionPadHeld[0] = 0;
        gSelectionPadLock = 1;
    }
    if (!gStockTimer && (gSelectionPadHeld[0] & 0x2000) && !gStockState && gStockAction == 2) {
        gStockIndex++;
        gStockDirection = 1;
        playSelectionSound(0, 2);
        gScorePortPressed[0] = 0;
        gSelectionPadHeld[0] = 0;
        gSelectionPadLock = 1;
    }
    if (gStockIndex < 0) {
        gStockIndex = 0;
        gStockDirection = 0;
        playSelectionSound(0, 4);
    }
    if (gStockIndex >= gStockLength) {
        gStockIndex = gStockLength - 1;
        gStockDirection = 0;
        playSelectionSound(0, 4);
    }
    if (gScorePortPressed[0] & 0x1000) {
        gStockPreviousAction = --gStockAction;
        playSelectionSound(0, 0);
    }
    if (gScorePortPressed[0] & 0x4000) {
        gStockPreviousAction = ++gStockAction;
        playSelectionSound(0, 0);
    }
    if (gStockAction >= 3) gStockAction = 0;
    if (gStockAction < 0) gStockAction = 2;
    if (gStockLength == 1) SKIP();
    if (gStockOwned == 1 && ITEM.kind == 1) SKIP();
    if (!ITEM.kind || (((volatile CampaignState *)gSelectionState)->progress[4] & 0x40000)) SKIP(); /* FAKE(expr): keep campaign loads in their branch */
    if (ITEM.kind == 2 && ((volatile CampaignState *)gSelectionState)->progress[1] < ITEM.price) SKIP(); /* FAKE(expr): keep campaign loads in their branch */
    if (gStockOwned == 1 && ITEM.kind == 1 && !gStockAvailable) gStockAction = 1;
    if ((gScorePortPressed[0] & 0x820) && !gStockTimer && !gStockAction && !(((volatile CampaignState *)gSelectionState)->progress[4] & 0x40000)) { /* FAKE(expr): keep campaign loads in their branch */
        gSelectionPadLock = 2;
        if (tradeSelectionStock(gStockIndex)) {
            gStockConfirm = 1;
            gStockAction = 2;
            playSelectionSound(1, 0);
        } else playSelectionSound(7, 0);
    }
    if ((gScorePortPressed[0] & 0x820) && gStockAction == 1) {
        gStockMenuResult = 2;
        gStockState = 2;
        playSelectionSound(1, 0);
    }
    if ((gScorePortPressed[0] & 0x50) && gStockState != 3) {
        gStockMenuResult = 2;
        gStockState = 2;
        playSelectionSound(4, 0);
    }
    if (gStockLastIndex != gStockIndex) {
        if (!gStockTimer) {
            switch (gStockDirection) {
            case 1: gStockTimer = 0; break;
            case -1: gStockTimer = 61; break;
            }
        } else {
            switch (gStockDirection) {
            case 1: MOVE(+=, gStockSteps, gStockTimer); break;
            case -1: MOVE(-=, gStockSteps, gStockTimer); break;
            }
        }
        gStockTimer += gStockDirection;
        if (gStockDirection == 1 && gStockTimer == 24) gStockChanged = 1;
        if (gStockDirection == -1 && gStockTimer == 27) gStockChanged = 1;
        if (gStockTimer == 0 || gStockTimer == 61) {
            gStockTimer = 0;
            gStockDirection = 0;
            gStockLastIndex = gStockIndex;
        }
    }
    if (gStockConfirm) {
        if (++gStockTimer > 150) {
            gStockMotion = 0;
            gStockConfirm = 0;
            gStockTimer = 0;
        } else {
            switch (gStockMotion) {
            case 0:
                MOVE(+=, gStockPreviewSteps, gStockTimer);
                if (gStockTimer >= 30) gStockMotion++;
                break;
            case 1:
                if (gStockTimer >= 119) gStockMotion++;
                break;
            case 2:
                MOVE(-=, gStockPreviewSteps, 150 - gStockTimer);
                if (gStockTimer >= 149) gStockMotion++;
                break;
            }
        }
    }
    if (gStockState == 1) gSelectionTransforms[0].p.y -= 2;
    if (gStockState == 2) {
#ifndef REGION_EUR
        gSelectionBackdrop[0] = 4;
        gSelectionBackdrop[1] = 4;
        gSelectionBackdrop[2] = 4;
#endif
        return gStockMenuResult;
    }
    return 0;
}
