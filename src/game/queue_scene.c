#include "types.h"

extern void drawFlightModels(void);
extern void drawWorldSprites(void);
extern void drawHorizon(void);
extern void gsClearOT(int, int, s32);
extern s32 gSceneTable;
extern s32 gAimTable;
extern s32 gGlyphOrderTable;

void queueMissionScene(void) {
    int table;
    table = gAimTable;
    __asm__("" : "=r"(table) : "0"(table)); /* FAKE(asm): load before clearing arguments */
    gsClearOT(0, 0, table);
    table = gSceneTable;
    __asm__("" : "=r"(table) : "0"(table)); /* FAKE(asm): load before clearing arguments */
    gsClearOT(0, 0, table);
    table = gGlyphOrderTable;
    __asm__("" : "=r"(table) : "0"(table)); /* FAKE(asm): load before clearing arguments */
    gsClearOT(0, 0, table);
    drawFlightModels();
    drawWorldSprites();
    drawHorizon();
}
