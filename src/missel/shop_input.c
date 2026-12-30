#include "campaign.h"

extern volatile CampaignState *gSelectionState;
extern volatile unsigned short gScorePortPressed[];
extern void playSelectionSound(int, int);
typedef struct { int id, field, price; } HangarItem;
extern HangarItem gHangarItems[];
int gShopState, gShopReceiptDelay, gShopPhase, gShopChoice, gShopPage, gShopPages;
#define ITEM gHangarItems[gSelectionState->otherIds[gSelectionState->otherIndex]]

void handleShopInput(void) {
    if (gShopState == 4) {
        if (gScorePortPressed[0] & 0x820) gShopReceiptDelay = 0;
        if (--gShopReceiptDelay < 0) gShopState = 1;
        return;
    }
    if (gShopPhase != 3) return;
    if (!gShopChoice) {
        gShopPhase = 2;
        gShopState = 1;
        gSelectionState->field130 = 0;
        gSelectionState->field128 = -1;
        return;
    }
    if (gScorePortPressed[0] & 0x820) {
        if (gSelectionState->progress[1] >= ITEM.price) {
            playSelectionSound(1, 0);
            gSelectionState->field128 = ITEM.id;
            gSelectionState->field130 = gShopPage;
            gShopPhase = 2;
            gShopState = 4;
            gShopReceiptDelay = 120;
            return;
        }
        playSelectionSound(7, 0);
    }
    if (gScorePortPressed[0] & 0x50) {
        playSelectionSound(4, 0);
        gShopPhase = 2;
        return;
    }
    if (gScorePortPressed[0] & 0x8000) {
        playSelectionSound(0, 1);
        gSelectionState->otherIndex--;
    }
    if (gScorePortPressed[0] & 0x2000) {
        playSelectionSound(0, 2);
        gSelectionState->otherIndex++;
    }
    if (gSelectionState->otherIndex < 0) {
        gSelectionState->otherIndex = 0;
        playSelectionSound(0, 4);
    }
    if (gSelectionState->otherIndex >= gSelectionState->otherCount) {
        gSelectionState->otherIndex = gSelectionState->otherCount - 1;
        playSelectionSound(0, 4);
    }
    if (gScorePortPressed[0] & 0x1000) {
        playSelectionSound(0, 0);
        gShopPage--;
    }
    if (gScorePortPressed[0] & 0x4000) {
        playSelectionSound(0, 0);
        gShopPage++;
    }
    if (gShopPage < 0) {
        gShopPage = 0;
        playSelectionSound(0, 4);
    }
    if (gShopPage >= gShopPages) {
        gShopPage = gShopPages - 1;
        playSelectionSound(0, 4);
    }
}
