#include "title_sprite.h"
#include "scene.h"

extern int gTitleBuffer, gTitlePaused, gTitleFreeze, gTitleTimer, gTitleRenderState;
extern int gTitleScanline, gTitlePan, gTitlePanX, gTitlePanY, gTitleDebug;
extern int gMenuVectorX, gMenuVectorY, gMenuVectorZ, gMenuLevel;
extern SelectionOT gTitleOT[];
extern TitleLine gTitleBox;
extern TitleSprite gTitleTextSprite;
extern u8 gTitlePackets[][6000];
extern int gsActiveBuffer(void);
extern void gsSetWorkBase(u8 *), gsClearOT(int, int, SelectionOT *);
extern void titleStubA(void), titleStubB(void), runTitleScript(MenuObject *), drawTitleObject(MenuObject *);
extern int readSoundCounter(int), VSync(int), ResetGraph(int);
extern void stopSoundCounter(int), gsSwapBuffers(void), panMenuScreen(int, int);
extern void gsSortClear(u8, u8, u8, SelectionOT *);
extern void gsSortRotatedSprite(TitleSprite *, SelectionOT *, int);
extern void drawTitleFont(void), drawTitleGlyphs(void), drawTitleStats(void);
extern void gsSortBox(TitleLine *, SelectionOT *, int), gsDrawOT(SelectionOT *);

void runTitleFrame(void) {
    int i;
    int r, g, b;
    gTitleBuffer = gsActiveBuffer();
    gsSetWorkBase(gTitlePackets[gTitleBuffer]);
    gsClearOT(0, 0, &gTitleOT[gTitleBuffer]);
    titleStubA();
    if (!gTitlePaused || !gTitleFreeze) {
        titleStubB();
        for (i = 0; i < 64; i++) {
            if (gMenuObjects[i].flags & 2) {
                runTitleScript(&gMenuObjects[i]);
                if (gTitleRenderState == 1) return;
            }
        }
        gTitleTimer++;
    }
    if (gTitleRenderState) return;
    for (i = 0; i < 64; i++) {
        if ((gMenuObjects[i].flags & 2) && (gMenuObjects[i].flags & 4))
            drawTitleObject(&gMenuObjects[i]);
    }
    DrawSync(0);
    gTitleScanline = readSoundCounter(0xF2000001);
    VSync(0);
    stopSoundCounter(0xF2000001);
    ResetGraph(1);
    gsSwapBuffers();
    if (gTitlePan == 1) panMenuScreen(gTitlePanX, gTitlePanY);
    r = (gMenuVectorX >> 8) * gMenuLevel / 32768;
    g = (gMenuVectorY >> 8) * gMenuLevel / 32768;
    b = (gMenuVectorZ >> 8) * gMenuLevel / 32768;
    gsSortClear(r, g, b, &gTitleOT[gTitleBuffer]);
    gsSortRotatedSprite(&gTitleTextSprite, &gTitleOT[gTitleBuffer], 0);
    drawTitleFont();
    drawTitleGlyphs();
    if (gTitleDebug) {
        drawTitleStats();
        gsSortBox(&gTitleBox, &gTitleOT[gTitleBuffer], 0);
    }
    gsDrawOT(&gTitleOT[gTitleBuffer]);
}
