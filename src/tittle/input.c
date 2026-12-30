#include "gpu.h"

extern unsigned gMenuPadHeld, gMenuPadEvents, gMenuPadPressed;
extern unsigned gTitlePadRepeat;
extern void readTitleMenuPads(void);
extern u8 gTitleGlyphBuffer[];
extern short gTitleTextWidth;
extern void expandMenuGlyph(u8 *, int);

void titleStubA(void) {}

void titleStubB(void) {}
int updateTitlePad(void) {
    readTitleMenuPads();
    gMenuPadPressed = 0;
    if (gMenuPadEvents) {
        gMenuPadPressed = gMenuPadEvents;
        gTitlePadRepeat = 0;
    } else if (gMenuPadHeld) {
        gTitlePadRepeat++;
        if (gTitlePadRepeat >= 30 && (gTitlePadRepeat - 30) % 5 == 0) {
            gMenuPadPressed = gMenuPadHeld;
        }
    }
    return 0;
}

void uploadTitleText(const u8 *line) {
    GpuRect rect;
    int i;
    rect.x = 832;
    rect.y = 119;
    rect.w = 4;
    rect.h = 15;
    for (i = 0; line[i];) {
        expandMenuGlyph(gTitleGlyphBuffer, (line[i] << 8) | line[i + 1]);
        LoadImage(&rect, (u32 *)gTitleGlyphBuffer);
        DrawSync(0);
        i += 2;
        rect.x += 4;
    }
    gTitleTextWidth = i / 2 * 16;
}
