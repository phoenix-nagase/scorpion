#include "campaign.h"

extern int gSelectionMusicRequest;
int gStockStep, gStockDelay, gStockResult;
extern void func_8003BA14(void);
extern int func_8003C284(void);

int func_8003CDD8(void) {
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
        func_8003BA14();
        break;
    case 1:
        gStockStep += func_8003C284();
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
