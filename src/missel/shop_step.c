#include "campaign.h"
short gSelectionSequence;
extern void fadeSequence(short, int, int), stopSequence(short);

extern int gSelectionMusicRequest;
int gShopStep, gShopDelay, gShopResult;
extern void func_800374CC(void);
extern int updateShop(void);

int func_800384C4(void) {
    if (gShopResult) {
        int result = gShopResult;
        if (!gShopDelay) gShopDelay = 8;
        if (--gShopDelay) return 0;
        gShopResult = 0;
        gShopDelay = 0;
        return result;
    }
    switch (gShopStep) {
    case 0:
        gShopStep++;
        func_800374CC();
        break;
    case 1:
        gShopStep += updateShop();
        break;
    case 2:
        fadeSequence(gSelectionSequence, 127, 30);
        gSelectionMusicRequest = 8;
        stopSequence(gSelectionSequence);
        gShopStep = 0;
        gShopResult = 1;
        break;
    case 3:
        gSelectionMusicRequest = 8;
        gShopStep = 0;
        gShopResult = -1;
        break;
    }
    return 0;
}
