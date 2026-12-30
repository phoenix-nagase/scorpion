#include "stop_menu.h"
#include "scene.h"

extern u32 *flushDebugFont(int);
extern int gStopDrawError, gStopBuffer;
extern SelectionOT gStopOT[];
extern void gsSortRotatedSprite(TitleSprite *, SelectionOT *, int);
extern void GsSortSprite(TitleSprite *, SelectionOT *, int);

void drawStopObject(MenuObject *obj) {
    int i, index, y;
    int pad[2]; /* FAKE(pad): preserve the stack frame */
    TitlePart *parts;
    StopList *list;
    StopRow *row;

    switch (obj->mode) {
    case 1:
        parts = obj->parts;
        i = 0;
        if (obj->count <= 0) break;
        for (;;) {
            parts[i].sprite.x = obj->offsetX / 256 + parts[i].x + parts[i].sprite.mx;
            parts[i].sprite.y = obj->offsetY / 256 + parts[i].y + parts[i].sprite.my;
            if (obj->value >= 0)
                parts[i].sprite.r = parts[i].sprite.g = parts[i].sprite.b = obj->value / 256;
            if (obj->x >= 0) parts[i].sprite.scaleX = obj->x / 256;
            if (obj->y >= 0) parts[i].sprite.scaleY = obj->y / 256;
            gsSortRotatedSprite(&parts[i].sprite, &gStopOT[gStopBuffer], 1);
            if (++i >= obj->count) return;
            __asm__(""); /* FAKE(asm): keep indexing in the jump delay slot */
        }
        break;
    case 2:
        list = obj->parts;
        index = (obj->offsetY / -4608) % 17;
        if (index < 0) index += list->count;
        row = &list->rows[index];
        y = obj->offsetY / 256 % 18 - 18;
        for (i = 0; i < list->count; i++) {
            if (row->state == 1) {
                row->sprite.y = y;
                GsSortSprite(&row->sprite, &gStopOT[gStopBuffer], 0);
            }
            row = row->next;
            y += 18;
        }
        break;
    case 0:
    default:
        gStopDrawError = 2;
        break;
    }
}

extern int gStopDebug, gStopScanline, gStopPaused, gStopFreeze, gStopTimer;
extern int gStopWindows[], gStopPan, gStopPanX, gStopPanY;
extern u8 gStopPackets[][4000];
extern int gsActiveBuffer(void);
extern void gsSetWorkBase(u8 *), gsClearOT(int, int, SelectionOT *);
extern void drawStopLine(int), stopFrameHook(void), stopUpdateHook(void), runStopScript(MenuObject *);
extern int readSoundCounter(int);
extern void printStopStats(void), stopSoundCounter(int), gsSwapBuffers(void);
extern void panMenuScreen(int, int), gsSortClear(int, int, int, SelectionOT *), gsDrawOT(SelectionOT *);
extern int VSync(int), ResetGraph(int);

void runStopFrame(void) {
    int i;
    gStopBuffer = gsActiveBuffer();
    gsSetWorkBase(gStopPackets[gStopBuffer]);
    gsClearOT(0, 0, &gStopOT[gStopBuffer]);
    if (gStopDebug) drawStopLine(gStopScanline);
    stopFrameHook();
    if (!gStopPaused || !gStopFreeze) {
        stopUpdateHook();
        for (i = 0; i < 16; i++) {
            if (gStopObjects[i].flags & 2) runStopScript(&gStopObjects[i]);
        }
        gStopTimer++;
    }
    for (i = 0; i < 16; i++) {
        if ((gStopObjects[i].flags & 2) && (gStopObjects[i].flags & 4))
            drawStopObject(&gStopObjects[i]);
    }
    DrawSync(0);
    gStopScanline = readSoundCounter(0xF2000001);
    if (gStopDebug) {
        printStopStats();
        flushDebugFont(gStopWindows[gStopBuffer]);
        DrawSync(0);
    }
    VSync(0);
    stopSoundCounter(0xF2000001);
    ResetGraph(1);
    gsSwapBuffers();
    if (gStopPan == 1) panMenuScreen(gStopPanX, gStopPanY);
    gsSortClear(0, 0, 0, &gStopOT[gStopBuffer]);
    gsDrawOT(&gStopOT[gStopBuffer]);
}
