#include "campaign.h"

extern volatile CampaignState *gSelectionState;
int gSelectionStep, gSelectionStartDelay, gSelectionPadDelay, gSelectionResetPad;
extern int gSelectionDone;
extern volatile short gSelectionPadHeld[], gScorePortPressed[];
short gSelectionNextScreen, gSelectionNextMode;
extern short gSelectionSequence, gSelectionBankId;
extern void selectionMenuHook(void), resetSelectionCampaign(void), advanceSelectionCampaign(void), applySelectionOptions(void);
extern void resetSelectionObjects(void), registerDemoSprites(void), registerStockCallbacks(void), registerMapCallbacks(void);
extern void registerShopCallbacks(void), registerHangarCallbacks(void), initTitleGlyphs(void);
extern int stepStockMenu(void), stepSelectionMap(void), stepShop(void), stepHangar(void);
extern int finishSelection(void), runSelectionFiles(void);
extern void closeSequence(short), SsVabClose(short);

void stepSelectionMenu(void) {
    if (gSelectionResetPad) {
        gSelectionPadDelay = 30;
        gSelectionResetPad = 0;
    }
    if (gSelectionPadDelay) {
        gSelectionPadDelay--;
        gSelectionPadHeld[0] = 0;
        gScorePortPressed[0] = 0;
    }
    switch (gSelectionStep) {
    case 0:
        if (gSelectionStartDelay++ < 3) break;
        selectionMenuHook();
        gSelectionStep += 2;
        if (!gSelectionState->flags[0]) resetSelectionCampaign();
        else advanceSelectionCampaign();
        applySelectionOptions();
        resetSelectionObjects();
        registerDemoSprites();
        registerStockCallbacks();
        registerMapCallbacks();
        registerShopCallbacks();
        registerHangarCallbacks();
        initTitleGlyphs();
        gSelectionNextScreen = 2;
        gSelectionNextMode = 0;
        gSelectionResetPad = 1;
        break;
    case 1:
        gSelectionStep += stepStockMenu();
        if (gSelectionStep != 1) gSelectionResetPad = 1;
        break;
    case 2:
        gSelectionStep += stepSelectionMap();
        if (gSelectionStep != 2) gSelectionResetPad = 1;
        break;
    case 3:
        gSelectionStep += stepShop();
        if (gSelectionStep != 3) gSelectionResetPad = 1;
        break;
    case 4:
        gSelectionStep += stepHangar();
        if (gSelectionStep != 4) gSelectionResetPad = 1;
        break;
    case 5:
        gSelectionStep += finishSelection();
        break;
    case 6:
        closeSequence(gSelectionSequence);
        SsVabClose(gSelectionBankId);
        gSelectionDone = 1;
        gSelectionStep = 0;
        selectionMenuHook();
        break;
    case 7:
        if (runSelectionFiles()) {
            gSelectionStep = 2;
            gSelectionResetPad = 1;
        }
        break;
    }
}
