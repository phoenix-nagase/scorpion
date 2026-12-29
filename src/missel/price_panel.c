#include "selection_task.h"

typedef struct { int attr; short x, y, x1, y1, a, b; } PriceBody;
typedef struct { short type, flags, x, y; int data[4]; short cx, cy; } PricePart;
typedef struct { int data[4]; } PriceBox;
extern PriceBox gSelectionPriceBar;
extern PriceBody gSelectionPriceBody;
extern PricePart gSelectionPriceMinus, gSelectionPriceFrame, gSelectionPriceDigits, gSelectionPriceUnit, gSelectionPriceFunds;
extern PricePart gSelectionPriceAircraft, gSelectionPriceOther, gSelectionPriceTotal, gSelectionPricePlus;
extern SelectionTask *createMenuSpriteGroup(short, PriceBody *, unsigned, PricePart *);
extern SelectionTask *createMenuBoxGroup(short, PriceBody *, unsigned, PriceBox *);

#define PLACE(code, px, py) \
    parts[n].type = (code); \
    parts[n].x = (px); \
    parts[n].y = (py)
#define ADD(part, code, px, py) \
    parts[n] = (part); \
    PLACE(code, px, py); \
    n++

void createPricePanel(short x, short y, int mode, int money, int price, short spriteId, short boxId) {
    PriceBody body;
    PricePart parts[12];
    PriceBox box = gSelectionPriceBar;
    SelectionTask *task;
    int n = 0;
    int negative = 0;
    if (mode != 1 && money < price) {
        negative = 1;
        parts[n] = gSelectionPriceMinus;
        PLACE(1, 128, 61);
        parts[n].cy = 497;
        n++;
    }
    ADD(gSelectionPriceFrame, 8, 0, 0);
    ADD(gSelectionPriceDigits, 1, 112, 16);
    ADD(gSelectionPriceDigits, 1, 112, 35);
    parts[n] = gSelectionPriceDigits;
    PLACE(1, 112, 61);
    if (negative) parts[n].cy = 497;
    n++;
    ADD(gSelectionPriceUnit, 1, 224, 16);
    ADD(gSelectionPriceUnit, 1, 224, 35);
    parts[n] = gSelectionPriceUnit;
    PLACE(1, 224, 61);
    if (negative) parts[n].cy = 497;
    n++;
    ADD(gSelectionPriceFunds, 1, 8, 16);
    switch (mode) {
    case 0: parts[n] = gSelectionPriceAircraft; break;
    case 1: parts[n] = gSelectionPriceAircraft; break;
    default: parts[n] = gSelectionPriceOther; break;
    }
    PLACE(1, 8, 35);
    n++;
    parts[n] = gSelectionPriceTotal;
    PLACE(1, 8, 61);
    if (negative) parts[n].cy = 497;
    n++;
    switch (mode) {
    case 0: parts[n] = gSelectionPriceMinus; break;
    case 1: parts[n] = gSelectionPricePlus; break;
    default: parts[n] = gSelectionPriceMinus; break;
    }
    PLACE(1, 128, 35);
    n++;
    task = createMenuSpriteGroup(spriteId, &gSelectionPriceBody, n, parts);
    task->priority = 40;
    task->state[0] = x;
    task->state[1] = y;
    task->state[2] = money;
    task->state[3] = price;
    switch (mode) {
    case 1:
        task->state[4] = __builtin_abs(money + price);
        if (task->state[4] > 9999999) task->state[4] = 9999999;
        task->state[5] = 0;
        task->state[7] = 1;
        break;
    case 0:
        task->state[7] = -1;
        task->state[4] = __builtin_abs(money - price);
        task->state[5] = negative;
        break;
    default:
        task->state[4] = __builtin_abs(money - price);
        task->state[5] = negative;
        task->state[7] = -1;
        break;
    }
    body.attr = gSelectionPriceBody.attr;
    body.x = x + 10;
    body.y = y + 54;
    body.x1 = x + 248;
    body.y1 = y + 58;
    task = createMenuBoxGroup(boxId, &body, 1, &box);
    task->priority = 39;
}
