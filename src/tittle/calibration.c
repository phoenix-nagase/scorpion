#include "title_nav.h"

extern int gTitleControlState;
extern TitlePart gTitleParts1[];
extern volatile u8 gTitlePadAxes[][4];
#define P(n) gTitleParts1[(n)]
#define SOUND(e) func_8004B2A8(e.a, e.b, 127, 127)

int calibrateTitlePad(MenuObject *obj, int player) {
    int mask = player ? 0x10000 : 1;
    switch (gTitleControlState) {
    case 0:
        P(1).sprite.attr = 0x40000000;
        P(1).sprite.v = 0;
        P(3).sprite.attr = 0;
        P(3).sprite.r = P(3).sprite.g = P(3).sprite.b = 64;
        P(4).sprite.attr = 0;
        switch (gSharedState->options[player]) {
        case 0: P(4).sprite.u = 0; break;
        case 1: P(4).sprite.u = 128; break;
        }
        if (gMenuPadEvents & 0x08000800) {
            SOUND(gTitleSelectSound);
            gSharedState->data[player] = gTitlePadAxes[player][0];
            gTitleControlState++;
        }
        break;
    case 1:
        P(1).sprite.v = 48;
        P(5).sprite.attr = 0;
        P(5).sprite.v = 0;
        P(5).x = 303;
        P(5).y = 156;
        P(6).sprite.attr = 0;
        P(6).sprite.v = 0;
        P(6).x = 344;
        P(6).y = 204;
        if (gMenuPadEvents & 0x08000800) {
            SOUND(gTitleSelectSound);
            (gSharedState->data + 4)[player] = gTitlePadAxes[player][0];
            gTitleControlState++;
        }
        break;
    case 2:
        P(5).sprite.attr = 0;
        P(5).sprite.v = 128;
        P(5).x = 305;
        P(5).y = 204;
        P(6).sprite.attr = 0;
        P(6).sprite.v = 128;
        P(6).x = 344;
        P(6).y = 156;
        if (gMenuPadEvents & 0x08000800) {
            SOUND(gTitleSelectSound);
            (gSharedState->data + 2)[player] = gTitlePadAxes[player][0];
            gTitleControlState++;
        }
        break;
    case 3:
        P(1).sprite.v = 96;
        P(3).sprite.r = P(3).sprite.g = P(3).sprite.b = 128;
        P(5).sprite.attr = 0x80000000;
        P(6).sprite.attr = 0x80000000;
        if (gMenuPadEvents & (0x08000800 | (mask << 5))) {
            SOUND(gTitleConfirmSound);
            P(3).sprite.r = P(3).sprite.g = P(3).sprite.b = 64;
            gTitleControlState++;
        } else if (gMenuPadEvents & (mask << 4)) {
            SOUND(gTitleExitSound);
            P(3).sprite.r = P(3).sprite.g = P(3).sprite.b = 64;
            gTitleControlState = 0;
        }
        break;
    case 4:
        if ((unsigned)(gSharedState->data[player] - 8) >= 240)
            gSharedState->data[player] = 128;
        if (gSharedState->data[player] - 8 < (gSharedState->data + 2)[player])
            (gSharedState->data + 2)[player] = 0;
        if (gSharedState->data[player] + 8 > (gSharedState->data + 4)[player])
            (gSharedState->data + 4)[player] = 255;
        P(1).sprite.attr = 0x80000000;
        P(3).sprite.attr = 0x80000000;
        P(4).sprite.attr = 0x80000000;
        ADVANCE();
        gTitleControlState = 0;
        break;
    }
    return 2;
}
