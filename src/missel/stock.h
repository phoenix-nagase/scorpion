#include "campaign.h"

extern CampaignState *gSelectionState;
typedef struct { int kind, id, price; } StockEntry;
extern StockEntry gStockEntries[];
extern int gStockBuyPrices[], gStockSellPrices[];
int gStockLength, gStockOwned, gStockAvailable, gStockLimit;
#define STOCK(i) gStockEntries[i]
#define BUY(i) (gStockBuyPrices[i] * gSelectionState->progress[3] / 100)
