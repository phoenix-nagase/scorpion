#include "stock.h"

void applyStockList(void) {
    int i;
    int pad[2]; /* FAKE(pad): keep the original stack frame */
    CampaignState *state;
    int n;
    __asm__(""); /* FAKE(asm): hold stack adjustment at entry */
    state = gSelectionState;
    n = gStockLength;
    __asm__("" : : "r"(state), "r"(n)); /* FAKE(asm): load the state before initializing the counter */
    i = 0;
    __asm__("" : : "r"(i), "r"(state), "r"(n) : "memory"); /* FAKE(asm): keep cursor initialization before clearing */
    ((volatile CampaignState *)state)->count = state->secondaryCount = 0; /* FAKE(expr): clear counts in reverse field order */
    if (n > 0) do {
        switch (STOCK(i).kind) {
        case 1:
            ((volatile CampaignState *)gSelectionState)->ids[gSelectionState->count++] = *(unsigned char *)&STOCK(i).id; /* FAKE(expr): retain the indexed byte write */
            break;
        case 2:
            gSelectionState->secondaryIds[gSelectionState->secondaryCount++] = *(unsigned char *)&STOCK(i).id;
            break;
        }
        i++;
    } while (i < gStockLength);
    gSelectionState->index = 0;
}
