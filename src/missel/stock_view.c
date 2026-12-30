#include "stock.h"
#include "selection_transform.h"

int gStockState, gStockChanged, gStockIndex, gStockTimer, gStockConfirm;
short gStockCallbackCF0, gStockCallbackCEC, gStockCallbackD3C, gStockCallbackD40;
extern int gHangarDepth[];
extern u8 gStockCaptionGroup[], gStockCaptionSprite[], gStockCardGroup[];
extern u8 *gHangarCards[][3];
extern int gStockFirstMotion[][6], gStockSecondMotion[][6];
extern void destroyMenuGroup(SelectionTask *), resetSelectionStream(void);
extern SelectionTask *createMenuSpriteGroup(int, void *, int, void *);
extern void createPricePanel(int, int, int, int, int, int, int);
extern int loadSelectionModel(int, int, unsigned);

#define ITEM STOCK(gStockIndex)
#define MODE (kind == 1 ? ({ \
    register unsigned raw __asm__("$2") = gSelectionState->progress[4]; /* FAKE(asm): read progress before setting the mode */ \
    register unsigned flag __asm__("$5") = raw >> 21; /* FAKE(asm): form the mode in a1 */ \
    flag; }) & 1 : ({ __asm__(""); 1; })) /* FAKE(asm): load fallback inside branch */
#define PRICE() createPricePanel(30, -180, kind != 2, gSelectionState->progress[1], ITEM.price, gStockCallbackD3C, gStockCallbackD40)
#define MOVE(steps, t) \
    g->position.x += steps[t][0]; \
    g->position.y += steps[t][1]; \
    g->position.z += steps[t][2]; \
    g->rotation.x += steps[t][3]; \
    g->rotation.y += steps[t][4]; \
    g->rotation.z += steps[t][5]

void updateStockView(SelectionTask *task) {
    SelectionModelGroup *g = (SelectionModelGroup *)task->groups;
    int kind, depth;
    if (gStockState == 2) {
        destroyMenuGroup(task);
        return;
    }
    if (gStockChanged) task->flags = 0;
    switch (task->flags) {
    case 0:
        task->visible = 0;
        kind = ITEM.kind;
        if (!kind) break;
        g->position.x = gStockIndex << 10;
        depth = gHangarDepth[ITEM.id];
        g->position.y = -40;
        g->position.z = depth;
        g->rotation.x = 0;
        g->rotation.z = 0;
        g->rotation.y = 0;
        task->flags++;
        createMenuSpriteGroup(gStockCallbackCF0, gStockCaptionGroup, 1, gStockCaptionSprite)->priority = 21;
        createMenuSpriteGroup(gStockCallbackCEC, gStockCardGroup, 1, gHangarCards[ITEM.id][0])->priority = 20;
        PRICE();
        resetSelectionStream();
        /* fall through */
    case 1:
        kind = ITEM.kind;
        task->flags += loadSelectionModel(ITEM.id, MODE, 0x1400);
        break;
    case 2:
        task->visible = 1;
        if (!gStockConfirm) break;
        task->state[0] = g->position.x;
        task->state[1] = g->position.y;
        task->state[2] = g->position.z;
        task->state[3] = g->rotation.x;
        task->state[4] = g->rotation.y;
        task->state[5] = g->rotation.z;
        task->flags++;
        break;
    case 3:
        MOVE(gStockFirstMotion, gStockTimer);
        if (gStockTimer >= 59) task->flags++;
        break;
    case 4:
        task->flags++;
        g->position.x = task->state[0] + gStockSecondMotion[0][0];
        g->position.y = task->state[1];
        g->position.z = task->state[2] + gStockSecondMotion[0][2] - 50;
        g->rotation.x = task->state[3];
        g->rotation.y = task->state[4] + gStockSecondMotion[0][4];
        g->rotation.z = task->state[5];
        break;
    case 5:
        task->visible = 0;
        kind = ITEM.kind;
        if (!kind) {
            g->position.x = (gStockIndex << 10) + 2048;
            depth = gHangarDepth[ITEM.id];
            g->position.y = -40;
            g->position.z = depth;
            g->rotation.x = 0;
            g->rotation.z = 0;
            g->rotation.y = 0;
            break;
        }
        task->flags += loadSelectionModel(ITEM.id, MODE, 0x1000);
        if (task->flags == 6) task->visible = 1;
        /* fall through */
    case 6:
        MOVE(gStockSecondMotion, gStockTimer - 60);
        if (gStockTimer >= 150) {
            task->flags = 2;
            kind = ITEM.kind;
            PRICE();
        }
        break;
    }
}
