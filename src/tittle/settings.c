#include "campaign.h"

extern CampaignState *gSharedState;
extern void func_80035B88(int), func_80035B98(void), func_80035BA8(void);

void initTitleSettings(void) {
    int i;
    gSharedState = (CampaignState *)0x80010000;
    if (!gSharedState->unknown[2]) {
        func_80035B88(1);
        func_80035B98();
        func_80035BA8();
        gSharedState->unknown[2] = 1;
        gSharedState->unknown[3] = 0;
        gSharedState->unknown[4] = 0;
        gSharedState->options[0] = 0;
        gSharedState->options[1] = 0;
        gSharedState->options[2] = 0;
        for (i = 0; i < 2; i++) {
            gSharedState->bindings[i][0][0] = 0x1000;
            gSharedState->bindings[i][0][1] = 0x4000;
            gSharedState->bindings[i][0][2] = 0x8000;
            gSharedState->bindings[i][0][3] = 0x2000;
            gSharedState->bindings[i][0][4] = 0x1;
            gSharedState->bindings[i][0][5] = 0x2;
            gSharedState->bindings[i][0][6] = 0x4;
            gSharedState->bindings[i][0][7] = 0x8;
            gSharedState->bindings[i][0][8] = 0x40;
            gSharedState->bindings[i][0][9] = 0x20;
            gSharedState->bindings[i][0][10] = 0x100;
            gSharedState->bindings[i][0][11] = 0x10;
            gSharedState->bindings[i][0][12] = 0x80;
            gSharedState->bindings[i][1][0] = 0x1000;
            gSharedState->bindings[i][1][1] = 0x4000;
            gSharedState->bindings[i][1][2] = 0x8000;
            gSharedState->bindings[i][1][3] = 0x2000;
            gSharedState->bindings[i][1][4] = 0x1;
            gSharedState->bindings[i][1][5] = 0x2;
            gSharedState->bindings[i][1][6] = 0x4;
            gSharedState->bindings[i][1][7] = 0x8;
            gSharedState->bindings[i][1][8] = 0x40;
            gSharedState->bindings[i][1][9] = 0x20;
            gSharedState->bindings[i][1][10] = 0x100;
            gSharedState->bindings[i][1][11] = 0x10;
            gSharedState->bindings[i][1][12] = 0x80;
            gSharedState->bindings[i][2][0] = 0x1000;
            gSharedState->bindings[i][2][1] = 0x4000;
            gSharedState->bindings[i][2][2] = 0x8000;
            gSharedState->bindings[i][2][3] = 0x2000;
            gSharedState->bindings[i][2][4] = 0x0;
            gSharedState->bindings[i][2][5] = 0x0;
            gSharedState->bindings[i][2][6] = 0x0;
            gSharedState->bindings[i][2][7] = 0x0;
            gSharedState->bindings[i][2][8] = 0x8;
            gSharedState->bindings[i][2][9] = 0x20;
            gSharedState->bindings[i][2][10] = 0x4;
            gSharedState->bindings[i][2][11] = 0x0;
            gSharedState->bindings[i][2][12] = 0x10;
            gSharedState->bindings[i][2][13] = 0x0;
            gSharedState->bindings[i][3][0] = 0x1000;
            gSharedState->bindings[i][3][1] = 0x4000;
            gSharedState->bindings[i][3][2] = 0x0;
            gSharedState->bindings[i][3][3] = 0x0;
            gSharedState->bindings[i][3][4] = 0x8000;
            gSharedState->bindings[i][3][5] = 0x2000;
            gSharedState->bindings[i][3][6] = 0x0;
            gSharedState->bindings[i][3][7] = 0x0;
            gSharedState->bindings[i][3][8] = 0x8;
            gSharedState->bindings[i][3][9] = 0x20;
            gSharedState->bindings[i][3][10] = 0x4;
            gSharedState->bindings[i][3][11] = 0x0;
            gSharedState->bindings[i][3][12] = 0x10;
            gSharedState->bindings[i][3][13] = 0x0;
        }
        gSharedState->progress[1] = 0;
        gSharedState->progress[2] = 100;
        gSharedState->progress[3] = 100;
        gSharedState->progress[4] = 0;
        gSharedState->data[0] = gSharedState->data[1] = 128;
        gSharedState->data[2] = gSharedState->data[3] = 0;
        gSharedState->data[4] = gSharedState->data[5] = 255;
    }
}
