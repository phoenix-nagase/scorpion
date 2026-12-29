#include "title_sprite.h"
#include "scene.h"

extern TitleLine gTitleLine, gTitleBox;
extern int gTitleMaxScanline, gTitleBuffer;
extern SelectionOT gTitleOT[];
extern void GsSortLine(TitleLine *, SelectionOT *, int);

void initTitleLine(void) {
    gTitleLine.attr = 0x40000000;
    gTitleLine.r = 0;
    gTitleLine.g = 0;
    gTitleLine.b = 255;
    gTitleLine.x0 = 0;
    gTitleLine.y0 = 0;
    gTitleLine.x1 = 639;
    gTitleLine.y1 = 0;
    gTitleBox.attr = 0x40000000;
    gTitleBox.x0 = 12;
    gTitleBox.y0 = 12;
    gTitleBox.x1 = 152;
    gTitleBox.y1 = 168;
    gTitleBox.r = 0;
    gTitleBox.g = 64;
    gTitleBox.b = 0;
}

void drawTitleLine(int y) {
    if (y > gTitleMaxScanline) gTitleMaxScanline = y;
    if (y < 222) {
        gTitleLine.r = gTitleLine.g = 0;
        gTitleLine.b = 255;
    } else {
        gTitleLine.r = (y >> 2) % 256;
        gTitleLine.g = gTitleLine.b = 0;
    }
    gTitleLine.y0 = gTitleLine.y1 = y % 256;
    gTitleLine.y0 *= 2;
    gTitleLine.y1 *= 2;
    GsSortLine(&gTitleLine, &gTitleOT[gTitleBuffer], 0);
}
