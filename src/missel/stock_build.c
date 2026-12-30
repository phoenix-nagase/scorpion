#include "stock.h"

void buildStockList(void) {
    int pad[4]; /* FAKE(pad): retain list workspace */
    register CampaignState *ptr __asm__("$2"); /* FAKE(asm): keep the count pointer in v0 */
    int n;
    int i;
    register CampaignState *state __asm__("$7"); /* FAKE(asm): retain the campaign pointer */
    int flags;

    state = gSelectionState;
    flags = *(volatile int *)&state->progress[4]; /* FAKE(expr): read campaign flags before clearing the list */
    gStockLength = 0;
    if (!(flags & 0x40000)) {
        i = 0;
        if (state->secondaryCount > 0) do {
            STOCK(gStockLength).kind = 2;
            STOCK(gStockLength).id = state->secondaryIds[i];
            STOCK(gStockLength).price = gStockBuyPrices[state->secondaryIds[i]] * state->progress[3] / 100;
            i++;
            __asm__(""); /* FAKE(asm): finish the price write before reloading the count */
            ptr = state;
            __asm__("" : "=r"(ptr) : "0"(ptr)); /* FAKE(asm): preserve the pointer copy */
            n = ptr->secondaryCount;
            gStockLength++;
        } while (i < n);
    }
    state = gSelectionState;
    i = 0;
    if (state->count > 0) do {
        STOCK(gStockLength).kind = 1;
        STOCK(gStockLength).id = state->ids[i];
        STOCK(gStockLength).price = gStockSellPrices[state->ids[i]];
        i++;
        __asm__(""); /* FAKE(asm): finish the price write before reloading the count */
        ptr = state;
        __asm__("" : "=r"(ptr) : "0"(ptr)); /* FAKE(asm): preserve the pointer copy */
        n = ptr->count;
        gStockLength++;
    } while (i < n);
    gStockOwned = gSelectionState->count;
    gStockAvailable = gSelectionState->secondaryCount;
}
