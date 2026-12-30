#include "title_nav.h"

void resetControllerBindings(int player, int style, int layout) {
    switch (style * 2 + layout) {
    case 0:
        gSharedState->bindings[player][0][0] = 0x1000;
        gSharedState->bindings[player][0][1] = 0x4000;
        gSharedState->bindings[player][0][2] = 0x8000;
        gSharedState->bindings[player][0][3] = 0x2000;
        gSharedState->bindings[player][0][4] = 0x1;
        gSharedState->bindings[player][0][5] = 0x2;
        gSharedState->bindings[player][0][6] = 0x4;
        gSharedState->bindings[player][0][7] = 0x8;
        gSharedState->bindings[player][0][8] = 0x40;
        gSharedState->bindings[player][0][9] = 0x20;
        gSharedState->bindings[player][0][10] = 0x100;
        gSharedState->bindings[player][0][11] = 0x10;
        gSharedState->bindings[player][0][12] = 0x80;
        break;
    case 1:
        gSharedState->bindings[player][1][0] = 0x1000;
        gSharedState->bindings[player][1][1] = 0x4000;
        gSharedState->bindings[player][1][2] = 0x8000;
        gSharedState->bindings[player][1][3] = 0x2000;
        gSharedState->bindings[player][1][4] = 0x1;
        gSharedState->bindings[player][1][5] = 0x2;
        gSharedState->bindings[player][1][6] = 0x4;
        gSharedState->bindings[player][1][7] = 0x8;
        gSharedState->bindings[player][1][8] = 0x40;
        gSharedState->bindings[player][1][9] = 0x20;
        gSharedState->bindings[player][1][10] = 0x100;
        gSharedState->bindings[player][1][11] = 0x10;
        gSharedState->bindings[player][1][12] = 0x80;
        break;
    case 2:
        gSharedState->bindings[player][2][0] = 0x1000;
        gSharedState->bindings[player][2][1] = 0x4000;
        gSharedState->bindings[player][2][2] = 0x8000;
        gSharedState->bindings[player][2][3] = 0x2000;
        gSharedState->bindings[player][2][4] = 0;
        gSharedState->bindings[player][2][5] = 0;
        gSharedState->bindings[player][2][6] = 0;
        gSharedState->bindings[player][2][7] = 0;
        gSharedState->bindings[player][2][8] = 0x8;
        gSharedState->bindings[player][2][9] = 0x20;
        gSharedState->bindings[player][2][10] = 0x4;
        gSharedState->bindings[player][2][11] = 0;
        gSharedState->bindings[player][2][12] = 0x10;
        gSharedState->bindings[player][2][13] = 0;
        break;
    case 3:
        gSharedState->bindings[player][3][0] = 0x1000;
        gSharedState->bindings[player][3][1] = 0x4000;
        gSharedState->bindings[player][3][2] = 0;
        gSharedState->bindings[player][3][3] = 0;
        gSharedState->bindings[player][3][4] = 0x2000;
        gSharedState->bindings[player][3][5] = 0x8000;
        gSharedState->bindings[player][3][6] = 0;
        gSharedState->bindings[player][3][7] = 0;
        gSharedState->bindings[player][3][8] = 0x8;
        gSharedState->bindings[player][3][9] = 0x20;
        gSharedState->bindings[player][3][10] = 0x4;
        gSharedState->bindings[player][3][11] = 0;
        gSharedState->bindings[player][3][12] = 0x10;
        gSharedState->bindings[player][3][13] = 0;
        break;
    }
}
