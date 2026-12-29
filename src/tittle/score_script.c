#include "title_sprite.h"

extern int gTitleTransition, gTitleTransitionTimer, gScoreWriting;
extern int runScoreFile(void);

int loadTitleScores(void) {
    switch (gTitleTransition) {
    case 1:
        gScoreWriting = 0;
        if (!runScoreFile()) break;
    case 0:
        gTitleTransition++;
        break;
    case 2:
        gTitleTransition = 0;
        ADVANCE();
        break;
    }
    return 2;
}

int saveTitleScores(void) {
    switch (gTitleTransitionTimer) {
    case 1:
        gScoreWriting = 1;
        if (!runScoreFile()) break;
    case 0:
        gTitleTransitionTimer++;
        break;
    case 2:
        gTitleTransitionTimer = 0;
        ADVANCE();
        break;
    }
    return 2;
}

extern int MoveImage(GpuRect *, int, int);

void drawTitleDigits(int value) {
    GpuRect rect;
    value %= 100;
    rect.x = 960 + (value / 10) * 4;
    rect.y = 64;
    rect.w = 4;
    rect.h = 32;
    MoveImage(&rect, 832, 135);
    rect.x = 960 + (value % 10) * 4;
    rect.y = 64;
    rect.w = 4;
    rect.h = 32;
    MoveImage(&rect, 836, 135);
    DrawSync(0);
}

extern u32 gTitleCharBitmap[][16][30];

void loadTitleNames(int page) {
    GpuRect rect;
    int i;
    rect.x = 832;
    rect.y = 119;
    rect.w = 4;
    rect.h = 15;
    for (i = 0; i < 16; i++, rect.x += 4) {
        LoadImage(&rect, gTitleCharBitmap[page][i]);
        DrawSync(0);
    }
}
