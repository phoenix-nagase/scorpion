#include "selection_transform.h"
#include "campaign.h"

int gShopPhase, gShopChoice, gShopState, gShopExit, gShopPage;
short gShopCallbackC6C, gShopCallbackC68, gShopCallbackCA4, gShopCallbackCA8;
extern volatile u16 gSelectionPadHeld[];
extern volatile CampaignState *gSelectionState;
extern int gHangarItems[][3], gShopPageMap[][3], gShopPageTop[][3], gShopPageBottom[][3];
extern int gShopLastSlot, gStockLastConfirm, gStockLastAction, gShopPreviewPitch, gShopPreviewYaw;
extern u8 gShopTurnGroup[], gHangarArrowSprite[], gShopTurnSprite[], gSelectionOfferBody[], *gShopPlaneLabels[];
extern unsigned gSelectionFrames;
extern void destroyMenuGroup(SelectionTask *), resetSelectionStream(void);
extern void createOfferPanel(short, short, int, int, int, int, int);
extern void createPricePanel(short, short, int, int, int, int, int);
extern SelectionTask *createMenuSpriteGroup(int, void *, int, void *);
extern int loadSelectionModel(int, int, unsigned);
extern void drawMenuText(int, int, int, int, int);

#define TURN(mask) ((gSelectionPadHeld[1] & (mask)) && (gSelectionPadHeld[1] & 2) && (gSelectionPadHeld[1] & 1))
#define ID gSelectionState->otherIds[gSelectionState->otherIndex]
#define ADD(sprite, i) \
    icon = createMenuSpriteGroup(gShopCallbackC6C, gShopTurnGroup, 1, sprite); \
    icon->priority = 40; \
    icon->state[0] = -128; \
    icon->state[1] = -24; \
    icon->state[2] = i
#define SNAP(axis, v) \
    if (__builtin_abs(g->rotation.axis + g->spin.axis - v) <= 45) { \
        g->rotation.axis = v; \
        g->spin.axis = 0; \
    }
#define PAGE gShopPageMap[gSelectionState->field1A8][gShopPage]

void updateShopAlternateChoice(SelectionTask *task) {
    SelectionModelGroup *g = (SelectionModelGroup *)task->groups;
    SelectionTask *icon;
    task->groups->nodes->flags = 1;
    if (gShopState == 2) {
        destroyMenuGroup(task);
        return;
    }
    g->rotation.x &= 4095;
    g->rotation.y &= 4095;
    g->rotation.z &= 4095;
    if (gShopPhase == 3 && gShopChoice) {
        if (task->state[0] != ID) {
            task->flags = 0;
            task->state[0] = ID;
        }
        gShopExit = 0;
        switch (task->flags) {
        case 0:
            g->position.x = -118;
            g->position.y = 145;
            g->position.z = 270;
            g->rotation.x = 0x1086;
            g->rotation.y = 0x3270;
            g->rotation.z = 0;
            g->spin.y = -9;
            task->visible = 0;
            task->flags++;
            resetSelectionStream();
            createOfferPanel(-300, -180, 0, gHangarItems[task->state[0]][0], task->state[0],
                             gHangarItems[task->state[0]][1], gHangarItems[task->state[0]][2]);
            ADD(gHangarArrowSprite, 0);
            ADD(gHangarArrowSprite, 1);
            ADD(gShopTurnSprite, 2);
            ADD(gShopTurnSprite, 3);
            icon = createMenuSpriteGroup(gShopCallbackC68, gSelectionOfferBody, 1, gShopPlaneLabels[task->state[0]]);
            icon->priority = 40;
            icon->state[0] = -128;
            icon->state[1] = -24;
            createPricePanel(30, -180, 2, gSelectionState->progress[1], gHangarItems[ID][2], gShopCallbackCA4, gShopCallbackCA8);
            gShopExit = 1;
            break;
        case 1:
            task->flags += loadSelectionModel(gHangarItems[task->state[0]][0], ((unsigned)gSelectionState->progress[4] >> 22) & 1, 0x400);
            break;
        case 2:
            task->active = 1;
            task->visible = 1;
            task->flags++;
            task->state[3] = g->position.z;
            task->state[4] = g->position.y;
            task->state[1] = 512;
            task->state[2] = 256;
            g->position.z = task->state[3] - task->state[1];
            g->position.y = task->state[4] + task->state[2];
            break;
        case 3:
            g->position.z = task->state[3] - task->state[1];
            g->position.y = task->state[4] + task->state[2];
            if (task->state[1] > 0) task->state[1] -= 8;
            if (task->state[2] > 0) task->state[2] -= 4;
            if (gShopState != 4) break;
            task->flags++;
            g->position.x = -118;
            g->position.y = 145;
            g->position.z = 270;
            if (__builtin_abs(g->rotation.x - 1024) < 2048) g->spin.x = 45;
            else g->spin.x = -45;
            if (__builtin_abs(g->rotation.y - 2048) < 2048) g->spin.y = 45;
            else g->spin.y = -45;
            g->spin.z = __builtin_abs(g->rotation.z) < 2048 ? 45 : ({ __asm__(""); -45; }); /* FAKE(asm): form both turns in the same register */
            goto snap; /* FAKE(goto): share axis checks */
        case 4:
            if (!*(int *)&g->spin.x && !g->rotation.z) task->flags++;
snap:
            SNAP(x, 1024);
            SNAP(y, 2048);
            SNAP(z, 0);
            break;
        case 5:
            if (gSelectionFrames & 1) g->velocity.y--;
            break;
        }
        if (gShopState != 4 && gShopState != 1) {
            drawMenuText(gShopPageTop[PAGE][0] + 256, gShopPageTop[PAGE][1] + 224, gShopPageTop[PAGE][2], 1, 0);
            drawMenuText(gShopPageBottom[PAGE][0] + 256, gShopPageBottom[PAGE][1] + 224, gShopPageBottom[PAGE][2], 1, 0);
        }
        if (TURN(0x8000)) g->rotation.y -= 45;
        if (TURN(0x2000)) g->rotation.y += 22;
        if (TURN(0x1000)) g->rotation.x += 22;
        if (TURN(0x4000)) g->rotation.x -= 22;
        if (TURN(8)) g->rotation.z += 22;
        if (TURN(4)) g->rotation.z -= 22;
        gShopLastSlot = g->position.x;
        __asm__("" ::: "memory"); /* FAKE(asm): flush each debug coordinate */
        gStockLastConfirm = g->position.y;
        __asm__("" ::: "memory"); /* FAKE(asm): flush each debug coordinate */
        gStockLastAction = g->position.z;
        __asm__("" ::: "memory"); /* FAKE(asm): flush each debug coordinate */
        gShopPreviewPitch = g->rotation.x;
        __asm__("" ::: "memory"); /* FAKE(asm): flush each debug coordinate */
        gShopPreviewYaw = g->rotation.y;
        __asm__("" ::: "memory"); /* FAKE(asm): flush each debug coordinate */
    } else {
        task->flags = 0;
        task->visible = 0;
        task->active = 0;
    }
}
