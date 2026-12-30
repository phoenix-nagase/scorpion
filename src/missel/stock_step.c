#include "campaign.h"

extern int gSelectionMusicRequest;
int gStockStep, gStockDelay, gStockResult;
extern void initStockMenu(void);
extern int handleStockInput(void);

int stepStockMenu(void) {
    if (gStockResult) {
        int result = gStockResult;
        if (!gStockDelay) gStockDelay = 8;
        if (--gStockDelay) return 0;
        gStockResult = 0;
        gStockDelay = 0;
        return result;
    }
    switch (gStockStep) {
    case 0:
        gStockStep++;
        initStockMenu();
        break;
    case 1:
        gStockStep += handleStockInput();
        break;
    case 2:
        gStockStep = 0;
        gStockResult = 1;
        gSelectionMusicRequest = 8;
        break;
    case 3:
        gStockStep = 0;
        gStockResult = 1;
        gSelectionMusicRequest = 8;
        break;
    }
    return 0;
}
