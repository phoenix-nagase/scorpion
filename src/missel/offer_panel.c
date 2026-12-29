#include "selection_task.h"

typedef struct { int attr; short x, y, x1, y1, a, b; } PriceBody;
typedef struct { short type, flags, x, y; int data[4]; short cx, cy; } PricePart;
typedef struct { short xy[4][2]; } OfferLabels;
typedef struct { short xy[2][2]; } OfferDigits;
typedef struct { short xy[3][2]; } OfferItems;
extern OfferLabels gSelectionOfferLabels;
extern OfferDigits gSelectionOfferDigits;
extern OfferItems gSelectionOfferItems, gSelectionOfferAnchorA, gSelectionOfferAnchorB;
extern PriceBody gSelectionOfferBody;
extern PricePart gSelectionOfferTitle, gSelectionPriceOther, gSelectionOfferGrade, gSelectionPriceDigits, gSelectionPriceUnit, gSelectionOfferAltTitle, gSelectionOfferAltLabel;
extern PricePart *gSelectionOfferPlanes[], *gSelectionOfferGrades[], *gSelectionOfferNames[];
extern short gSelectionOfferId, gSelectionOfferAltId;
extern SelectionTask *createMenuSpriteGroup(short, PriceBody *, unsigned, PricePart *);

#define PLACE(arr, i, source, positions) \
    arr[i] = (source); \
    arr[i].x = positions.xy[i][0]; \
    arr[i].y = positions.xy[i][1]

#define GROUP(arr, i, id, count, coords) \
    gSelectionOfferBody.a = coords.xy[i][0]; \
    gSelectionOfferBody.b = coords.xy[i][1]; \
    task = createMenuSpriteGroup(id, &gSelectionOfferBody, count, arr); \
    task->priority = 40; \
    task->state[0] = x; \
    task->state[1] = y

void createOfferPanel(short x, short y, int mode, int plane, int name, int grade, int price) {
    PricePart labels[4], digits[2], items[3];
    OfferLabels l = gSelectionOfferLabels;
    OfferDigits d = gSelectionOfferDigits;
    OfferItems p = gSelectionOfferItems;
    OfferItems a = gSelectionOfferAnchorA;
    OfferItems b = gSelectionOfferAnchorB;
    int n, m, k;
    SelectionTask *task;
    switch (mode) {
    case 0:
        PLACE(labels, 0, gSelectionOfferTitle, l);
        PLACE(labels, 1, *gSelectionOfferPlanes[plane], l);
        PLACE(labels, 2, gSelectionPriceOther, l);
        PLACE(labels, 3, gSelectionOfferGrade, l);
        PLACE(digits, 0, gSelectionPriceDigits, d);
        PLACE(digits, 1, gSelectionPriceDigits, d);
        PLACE(items, 0, gSelectionPriceUnit, p);
        PLACE(items, 1, *gSelectionOfferGrades[grade], p);
        PLACE(items, 2, *gSelectionOfferNames[name], p);
        GROUP(labels, 0, gSelectionOfferId, 4, a);
        task->state[2] = price;
        GROUP(digits, 1, gSelectionOfferId, 2, a);
        GROUP(items, 2, gSelectionOfferId, 3, a);
        break;
    case 1:
        n = 3;
        PLACE(labels, 0, gSelectionOfferAltTitle, l);
        PLACE(labels, 1, *gSelectionOfferPlanes[plane], l);
        PLACE(labels, 2, gSelectionOfferAltLabel, l);
        if (grade < 3) {
            PLACE(labels, 3, gSelectionOfferGrade, l);
            n = 4;
        }
        m = 1;
        PLACE(digits, 0, gSelectionPriceDigits, d);
        if (grade < 3) {
            PLACE(digits, 1, gSelectionPriceDigits, d);
            m = 2;
        }
        k = 1;
        PLACE(items, 0, gSelectionPriceUnit, p);
        if (grade < 3) {
            PLACE(items, 1, *gSelectionOfferGrades[grade], p);
            k = 2;
        }
        GROUP(labels, 0, gSelectionOfferAltId, n, b);
        task->state[2] = price;
        GROUP(digits, 1, gSelectionOfferAltId, m, b);
        GROUP(items, 2, gSelectionOfferAltId, k, b);
        break;
    }
}
