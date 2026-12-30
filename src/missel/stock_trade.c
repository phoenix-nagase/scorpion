#include "stock.h"

extern void applyStockList(void);

int tradeSelectionStock(int i) {
    switch (STOCK(i).kind) {
    case 1:
        if (gStockOwned > 1 && gStockOwned < 32) {
            __asm__(""); /* FAKE(asm): hold the price cap until the sale */
            gSelectionState->progress[1] += STOCK(i).price;
            if (*(volatile int *)&gSelectionState->progress[1] > 9999999) gSelectionState->progress[1] = 9999999; /* FAKE(expr): reload the sale balance before clamping */
            STOCK(i).kind = 0;
            STOCK(i).price = BUY(STOCK(i).id);
            gStockOwned--;
            gStockAvailable++;
        } else return 0;
        break;
    case 2:
        if (gStockOwned > 0 && gStockOwned < gStockLimit) {
            gSelectionState->progress[1] -= STOCK(i).price;
            STOCK(i).kind = 1;
            STOCK(i).price = gStockSellPrices[STOCK(i).id];
            gStockOwned++;
            gStockAvailable--;
        } else return 0;
        break;
    default:
        return 0;
    }
    applyStockList();
    return 1;
}
