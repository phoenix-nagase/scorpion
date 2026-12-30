#include "selection_task.h"

extern volatile u16 gScorePortPressed[];
extern void runShopScript(void), handleShopInput(void);
extern int stepShopText(void);
extern void playSelectionSound(int, int);
extern SelectionTask *createMenuSpriteGroup(short, void *, int, void *);
extern u8 gSelectionPriceBody[], gSelectionPriceFrame[];
short gShopCallbackE70;
int gShopMode, gShopPhase, gShopState;
SelectionTask *gShopPriceFrame;

int updateShop(void) {
    runShopScript();
    switch (gShopMode) {
    case 0:
        if (gScorePortPressed[0] & 0x50) {
            playSelectionSound(4, 0);
            gShopMode = 4;
        } else gShopMode += stepShopText();
        break;
    case 1:
        gShopMode++;
        gShopPriceFrame = createMenuSpriteGroup(gShopCallbackE70, gSelectionPriceBody, 1, gSelectionPriceFrame);
        gShopPriceFrame->priority = 40;
        gShopPhase = 1;
        break;
    case 2:
        if (gShopPhase != 3 && (gScorePortPressed[0] & 0x50)) {
            playSelectionSound(4, 0);
            gShopMode = 4;
        } else {
            handleShopInput();
            if (gShopState == 1) gShopMode++;
            else if (gShopState == 3) gShopMode += 2;
        }
        break;
    case 3:
        gShopMode = 0;
        gShopState = 2;
        return 1;
    case 4:
        gShopMode = 0;
        gShopState = 2;
        return 2;
    }
    return 0;
}
