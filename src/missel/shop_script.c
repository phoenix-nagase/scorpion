#include "selection_task.h"

extern SelectionTask *createMenuSpriteGroup(short, void *, int, void *);
extern SelectionTask *createShopIcon(int, int, int, int, int);
extern void createShopIndicator(int), playSelectionSound(int, int);
extern void setSelectionTransform(int, short, short, short, short, int);
extern void startSelectionTransform(int, short, short, short, short, short, int);
extern void startSelectionTransformAlt(int, short, short, short, short, short, int);
extern void enableSelectionWidget(int), disableSelectionWidget(int);
extern void stopSelectionTransform(int), resetSelectionTransform(int);
extern u8 gShopScriptFrame[], gShopScriptParts[];
extern SelectionTask *gSelectionWidgets[];
extern int gShopWidgetFlags[], gShopIconFlags[];
SelectionTask *gShopPartner;
SelectionGroup *gShopParent;
int gShopScriptState, gShopClock;
short gShopCallbackE14;
typedef struct {
    int delay, action, slot, time, x, y, w, h, angle;
} ShopCommand;
ShopCommand *gShopScript;
int gShopPosition, gShopDelayTicks, gShopCommand, gShopWidget;
int gShopTime, gShopX, gShopY, gShopWidth, gShopHeight, gShopAngle;

int runShopScript(void) {
    SelectionTask *first, *task;
    ShopCommand *cmd;
    switch (gShopScriptState) {
    case 0:
        gShopPosition = 0;
        gShopDelayTicks = 0;
        gShopCommand = 0;
        first = createMenuSpriteGroup(gShopCallbackE14, gShopScriptFrame, 2, gShopScriptParts);
        first->priority = 10;
        gSelectionWidgets[0] = first;
        gShopPartner = first;
        gShopParent = first->groups;
        gShopScriptState++;
        /* fall through */
    case 1:
        while (!gShopDelayTicks) {
            switch (gShopCommand) {
            case 1:
                task = createShopIcon(gShopTime, gShopX, gShopWidget, gShopY, gShopWidth);
                gSelectionWidgets[gShopWidget] = task;
                gShopWidgetFlags[gShopWidget] = gShopIconFlags[gShopTime];
                break;
            case 2: enableSelectionWidget(gShopWidget); break;
            case 3: disableSelectionWidget(gShopWidget); break;
            case 4: setSelectionTransform(gShopWidget, gShopX + 32, gShopY, gShopWidth, gShopHeight, gShopAngle); break;
            case 5: startSelectionTransform(gShopWidget, gShopTime, gShopX, gShopY, gShopWidth, gShopHeight, gShopAngle); break;
            case 6: startSelectionTransformAlt(gShopWidget, gShopTime, gShopX, gShopY, gShopWidth, gShopHeight, gShopAngle); break;
            case 7: stopSelectionTransform(gShopWidget); break;
            case 8: resetSelectionTransform(gShopWidget); break;
            case 9:
                playSelectionSound(6, 0);
                createShopIndicator(gShopWidget);
                break;
            case 10: return 1;
            }
            cmd = &gShopScript[gShopPosition++];
            gShopDelayTicks = cmd->delay;
            gShopCommand = cmd->action;
            gShopWidget = cmd->slot - 1;
            gShopTime = cmd->time;
            gShopX = cmd->x;
            gShopY = cmd->y;
            gShopWidth = cmd->w;
            gShopHeight = cmd->h;
            gShopAngle = cmd->angle;
        }
        gShopDelayTicks--;
        break;
    }
    gShopClock++;
    return 0;
}
