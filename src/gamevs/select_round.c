#include "types.h"

typedef struct { int entries[16]; } RoundConfig;
extern RoundConfig gRoundConfig;
extern int gPreviousChoices[], gPlayerModes[], gDiscState0, gDiscState1;
extern int gVersusSelections[], gVsGaugeLevels[], gHighlightedChoice, gStartPlayer;
extern int gTintCounter, gPressedButtons, gFlightButtons, gTextTableIndex;
extern u8 gSelectionQuads[][36], gPlayerFlights[], gTextOrderTables[], gVersusPacketsA[];
extern char gVsRoundText[];
extern u8 *gAimTable;

void ClearImage(s16 *, int, int, int);
void initSelectionScreen(void);
void initView(void);
void initVersusLights(void);
void initVersusEffects(void);
void loadSelectionLayout(void);
void initSelectQuad(void *, int, int, int, int, int, int);
void updateSelectionChange(void);
int updateVsSelection(int);
void dispatchSelectionEffects(void);
void drawDebugText(int, int, char *);
int gsActiveBuffer(void);
void gsSetWorkBase(void *);
void gsClearOT(int, int, void *);
void gsSortRotatedSprite(void *, void *, int);
void drawSelectionModels(void);
void drawVsRatings(int);
void updateDiscTrack(void);
void VSync(int);
void stopSoundCounter(int);
void gsSwapBuffers(void);
void gsDrawOT(void *);
void readFlightControls(void);
int biosRand(void);
void biosSeedRandom(int);
void ResetGraph(int);
void SetDispMask(int);
void MoveImage(s16 *, int, int);
void DrawSync(int);

int selectVersusRound(void) {
    s16 rect[4];
    RoundConfig config;
    register int ticks __asm__("$19") = 0; /* FAKE(asm): preserve register allocation */
    register int width __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int palette __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register int status __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register int confirm __asm__("$20"); /* FAKE(asm): preserve register allocation */
    register int tileW __asm__("$21"); /* FAKE(asm): preserve register allocation */
    register int tileH __asm__("$22"); /* FAKE(asm): preserve register allocation */
    register u8 *tables __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int *models __asm__("$18"); /* FAKE(asm): preserve register allocation */
    register int value __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int tmp __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int *choices __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int *modes __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register s16 *xy __asm__("$3"); /* FAKE(asm): preserve register allocation */

    register int a0 __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register u8 *ptr __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int a1 __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int a2 __asm__("$6"); /* FAKE(asm): preserve register allocation */

    config = gRoundConfig;
    rect[0] = 0;
    rect[1] = 0;
    rect[2] = 640;
    rect[3] = 480;
    ClearImage(rect, 0, 0, 0);
    width = 240;
    initSelectionScreen();
    palette = 492;
    initView();
    confirm = 2;
    initVersusLights();
    tileW = 64;
    initVersusEffects();
    tileH = 256;
    loadSelectionLayout();
    initSelectQuad(gSelectionQuads[0], 832, 256, 128, width, 0, palette);
    initSelectQuad(gSelectionQuads[1], 864, 256, 128, width, 0, palette);
    initSelectQuad(gSelectionQuads[2], 896, 256, 64, width, 0, palette);
    choices = gPreviousChoices;
    __asm__("" : "=r"(choices) : "0"(choices)); /* FAKE(asm): preserve load and argument order */
    choices[0] = choices[1] = 255;
    modes = gPlayerModes;
    __asm__("" : "=r"(modes) : "0"(modes)); /* FAKE(asm): preserve load and argument order */
    modes[0] = modes[1] = 0;
    xy = (s16 *)&gSelectionQuads[0][4];
    __asm__("" : "=r"(xy) : "0"(xy)); /* FAKE(asm): preserve load and argument order */
    xy[0] = -320;
    xy[1] = -240;
    xy[18] = -64;
    xy[19] = -240;
    xy[36] = 192;
    xy[37] = -240;
    __asm__("" : "=r"(confirm) : "0"(confirm)); /* FAKE(asm): preserve load and argument order */
    gDiscState0 = 2;
    gDiscState1 = 1;
    tables = gTextOrderTables;
    models = (int *)(gPlayerFlights + 36);
    for (;;) {
        updateSelectionChange();
        status = updateVsSelection(0);
        status |= updateVsSelection(1);
        dispatchSelectionEffects();
        drawDebugText(350, 320, gVsRoundText);
        value = gsActiveBuffer();
        gTextTableIndex = value;
        tmp = value << 2;
        tmp = (tmp + value) << 2;
        gAimTable = (u8 *)(tmp + (int)tables);
        gsSetWorkBase((u8 *)((value << 17) + (int)gVersusPacketsA));
        value = gTextTableIndex;
        a0 = 0;
        a1 = 0;
        __asm__("" : "=r"(a0), "=r"(a1) : "0"(a0), "1"(a1), "r"(value)); /* FAKE(asm): preserve load and argument order */
        gsClearOT(a0, a1, (void *)(value * 20 + (int)tables));
        value = gTextTableIndex;
        ptr = gSelectionQuads[2];
        a2 = 2047;
        __asm__("" : "=r"(ptr), "=r"(a2) : "0"(ptr), "1"(a2), "r"(value)); /* FAKE(asm): preserve load and argument order */
        gsSortRotatedSprite(ptr, (void *)(value * 20 + (int)tables), a2);
        value = gTextTableIndex;
        ptr = gSelectionQuads[1];
        a2 = 2047;
        __asm__("" : "=r"(ptr), "=r"(a2) : "0"(ptr), "1"(a2), "r"(value)); /* FAKE(asm): preserve load and argument order */
        gsSortRotatedSprite(ptr, (void *)(value * 20 + (int)tables), a2);
        value = gTextTableIndex;
        ptr = gSelectionQuads[0];
        a2 = 2047;
        __asm__("" : "=r"(ptr), "=r"(a2) : "0"(ptr), "1"(a2), "r"(value)); /* FAKE(asm): preserve load and argument order */
        gsSortRotatedSprite(ptr, (void *)(value * 20 + (int)tables), a2);
        drawSelectionModels();
        drawVsRatings(0);
        drawVsRatings(1);
        updateDiscTrack();
        VSync(0);
        stopSoundCounter(0xF2000001);
        updateDiscTrack();
        gsSwapBuffers();
        gsDrawOT((void *)(gTextTableIndex * 20 + (int)tables));
        readFlightControls();
        if (status == 1) {
            VSync(0);
            return 0;
        }
        if (status == confirm) {
            choices = gVersusSelections;
            __asm__("" : "=r"(choices) : "0"(choices)); /* FAKE(asm): preserve load and argument order */
            models[0] = choices[0] & 15;
            value = choices[1];
            choices = gVsGaugeLevels;
            __asm__("" : "=r"(choices) : "0"(choices)); /* FAKE(asm): preserve load and argument order */
            models[242] = value & 15;
            models[103] = confirm - choices[0];
            value = choices[1];
            status = gHighlightedChoice;
            value = confirm - value;
            models[345] = value;
            if (status == 3) {
                value = biosRand();
                tmp = 10922;
                __asm__("" : "=r"(tmp) : "0"(tmp)); /* FAKE(asm): preserve load and argument order */
                value /= tmp;
                tmp = value % status;
                gStartPlayer = tmp;
            } else {
                __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
                gStartPlayer = gHighlightedChoice;
            }
            biosSeedRandom(ticks);
            VSync(0);
            ResetGraph(3);
            SetDispMask(1);
            gPressedButtons = 0;
            gFlightButtons = 0;
            rect[0] = 640;
            rect[1] = 0;
            rect[2] = tileW;
            rect[3] = tileH;
            MoveImage(rect, 320, 0);
            DrawSync(0);
            rect[0] = 704;
            rect[1] = 0;
            rect[2] = tileW;
            rect[3] = tileH;
            MoveImage(rect, 384, 256);
            DrawSync(0);
            return 1;
        }
        gTintCounter++;
        ticks++;
    }
}
