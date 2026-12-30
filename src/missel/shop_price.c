#include "selection_transform.h"
#include "../tittle/title_sprite.h"

int gShopState, gShopExit, gShopPhase, gShopChoice;
extern unsigned gSelectionFrames;
extern void playSelectionSound(int, int), destroyMenuGroup(SelectionTask *);
extern void setSelectionFont(int, short, short, short, short, short, short, short, int, u8);
extern short drawSelectionDecimal(int, int, int, u16, u16);
typedef struct { int fields[5]; TitleSprite *sprite; int tail[2]; } ShopDigit;
#define COLOR(value) \
    (*slot)->r = value; \
    (*slot)->g = value; \
    (*slot)->b = value
#define FONT(line) setSelectionFont(27, 64, 112, 12, 16, 320, line, 4096, 0, 127)
#define PRICE(y, n) drawSelectionDecimal(task->state[0] + 128, task->state[1] + y, (n) * 100, 9, 0)

void updateShopPrice(SelectionTask *task) {
    SelectionSpriteGroup *g = (SelectionSpriteGroup *)task->groups;
    ShopDigit *nodes;
    u8 pad[16]; /* FAKE(pad): retain price workspace */
    int i;
    if (gShopState == 2 || gShopExit) {
        destroyMenuGroup(task);
        return;
    }
    if (gShopPhase == 3 && gShopChoice) {
        switch (task->flags) {
        case 0:
            g->position.x = task->state[0];
            g->position.y = task->state[1];
            task->state[6] = 0;
            nodes = (ShopDigit *)g->base.nodes;
            i = 0;
            if (g->base.count > 0) {
                TitleSprite **slot = &nodes->sprite;
                do {
                    COLOR(0);
                    i++;
                    slot += 8;
                } while (i < g->base.count);
            }
            task->flags++;
            break;
        case 1:
            nodes = (ShopDigit *)g->base.nodes;
            i = 0;
            if (g->base.count > 0) {
                TitleSprite **slot = &nodes->sprite;
                do {
                    COLOR(task->state[6]);
                    i++;
                    slot += 8;
                } while (i < g->base.count);
            }
            if (task->state[6] < 128) task->state[6] += 4;
            else task->flags++;
            break;
        case 2:
            FONT(496);
            PRICE(16, task->state[2]);
            PRICE(35, task->state[3]);
            if (task->state[5]) FONT(497);
            PRICE(61, task->state[4]);
            if (gShopState == 4) {
                task->state[7] = (task->state[3] / 120) * task->state[7];
                task->flags++;
            }
            break;
        case 3:
            if (!(gSelectionFrames & 3)) {
                if (task->state[7] > 0) playSelectionSound(9, gSelectionFrames % 3);
                else playSelectionSound(11, gSelectionFrames % 3);
            }
            task->state[2] += task->state[7];
            if (*(volatile int *)&task->state[7] > 0) FONT(496); /* FAKE(expr): reload balance direction */
            else FONT(497);
            PRICE(16, task->state[2]);
            PRICE(35, 0);
            if (task->state[5]) FONT(497);
            PRICE(61, 0);
            break;
        }
    } else {
        task->visible = 0;
        task->mode++;
    }
}
