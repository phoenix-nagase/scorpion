#include "types.h"

#ifdef REGION_EUR
#define VS_COUNTER_OFFSET 32
#else
#define VS_COUNTER_OFFSET 0
#endif

extern int gCueDisabled, gPressedButtons, D_80074588, gTextTableIndex;
extern int gTintCounter, gRoundDelay, gVsCenterX, gVsScale;
extern s16 gGsCenter[];
extern u8 gTextOrderTables[], gVersusPacketsA[];
extern u8 *gAimTable;

void restoreFlightVolume(void);
void muteFlight(void);
void updatePlayerFlight(int);
void dispatchVsObjects(void);
void dispatchVsSmallObjects(void);
void dispatchVsEffects(void);
void selectFirstView(void);
void selectSecondView(void);
void prepareVersusView(int);
void placeTerrain(int);
void playVsSoundSlots(int);
void gsUpdateDrawOffset(void);
int gsActiveBuffer(void);
void gsSetWorkBase(void *);
void queueVersusView(void *, int);
void drawRoundTiles(int);
void drawFlightHud(int);
void updateDiscTrack(void);
void DrawSync(int);
int readSoundCounter(int);
void VSync(int);
void stopSoundCounter(int);
void gsSwapBuffers(void);
void gsSetViewClip(s16 *);
void gsDrawOT(void *);
void readFlightControls(void);

void updateVersusFrame(void) {
    s16 rect[4];
    register int value __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int tmp __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int width __asm__("$18"); /* FAKE(asm): preserve register allocation */
    register int scale __asm__("$19"); /* FAKE(asm): preserve register allocation */
    register s16 *center __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register u8 *tables __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int height __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register u8 *base __asm__("$16"); /* FAKE(asm): preserve register allocation */

    tmp = gCueDisabled;
    __asm__("" : "=r"(tmp) : "0"(tmp) : "memory"); /* FAKE(asm): reload object fields */
    if (tmp != 1) {
        tmp = gPressedButtons;
        if ((tmp & 0x800) || (value = tmp & 0x8000000)) {
            if (D_80074588) {
                if (D_80074588 >= 21) {
                    D_80074588 = 0;
                    restoreFlightVolume();
                }
            } else {
                D_80074588 = 1;
                muteFlight();
            }
        }
    }
    if (!D_80074588) {
        updatePlayerFlight(0);
        updatePlayerFlight(1);
        scale = 360;
        dispatchVsObjects();
        width = 120;
        dispatchVsSmallObjects();
        dispatchVsEffects();
        selectFirstView();
        prepareVersusView(0);
        placeTerrain(0);
        playVsSoundSlots(0);
        gVsCenterX = 88;
        gVsScale = scale;
        __asm__ volatile("" : : : "memory", "$16", "$2"); /* FAKE(asm): reload object fields */
        center = gGsCenter;
        __asm__("" : "=r"(center) : "0"(center)); /* FAKE(asm): preserve load and argument order */
        center[0] = 88;
        center[1] = width;
        gsUpdateDrawOffset();
        value = gsActiveBuffer();
        gTextTableIndex = value;
        __asm__("" : "=r"(value) : "0"(value) : "memory"); /* FAKE(asm): reload object fields */
        tmp = (value * 5) << 2;
        tables = gTextOrderTables;
        gAimTable = (u8 *)(tmp + (int)tables);
        __asm__ volatile("" : : : "memory", "$4"); /* FAKE(asm): reload object fields */
        gsSetWorkBase((u8 *)((value << 17) + (int)gVersusPacketsA));
        queueVersusView(gAimTable, 0);
        drawRoundTiles(0);
        drawFlightHud(0);
        tables += 40;
        selectSecondView();
        gVsCenterX = 230;
        gVsScale = scale;
        __asm__ volatile("" : : : "memory", "$2"); /* FAKE(asm): reload object fields */
        center[0] = 230;
        center[1] = width;
        gsUpdateDrawOffset();
        prepareVersusView(1);
        placeTerrain(1);
        playVsSoundSlots(1);
        gAimTable = (u8 *)(gTextTableIndex * 20 + (int)tables);
        queueVersusView(gAimTable, 1);
        drawRoundTiles(1);
        drawFlightHud(1);
        updateDiscTrack();
        DrawSync(0);
        tmp = readSoundCounter(0xF2000001);
        __asm__("" : "=r"(tmp) : "0"(tmp)); /* FAKE(asm): preserve load and argument order */
        if (tmp < 271 + VS_COUNTER_OFFSET) {
            while (readSoundCounter(0xF2000001) < 300 + VS_COUNTER_OFFSET) {}
            VSync(0);
        } else if ((value = tmp < 510 + VS_COUNTER_OFFSET))
            VSync(0);
        stopSoundCounter(0xF2000001);
        width = 159;
        gsSwapBuffers();
        rect[0] = 0;
        rect[1] = 0;
        rect[2] = width;
        __asm__ volatile("" : : : "$17", "memory"); /* FAKE(asm): reload object fields */
        height = 240;
        rect[3] = height;
        __asm__ volatile("" : : : "$4", "memory"); /* FAKE(asm): reload object fields */
        gsSetViewClip(rect);
        value = gTextTableIndex;
        base = gTextOrderTables;
        gsDrawOT((u8 *)(value * 20 + (int)base));
        rect[0] = 160;
        rect[1] = 0;
        rect[2] = width;
        rect[3] = height;
        __asm__ volatile("" : : : "$4", "memory"); /* FAKE(asm): reload object fields */
        gsSetViewClip(rect);
        value = gTextTableIndex;
        base += 40;
        gsDrawOT((u8 *)(value * 20 + (int)base));
        readFlightControls();
        gTintCounter++;
        gRoundDelay--;
    } else {
        value = 65535;
        tmp = ++D_80074588;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        if (value < tmp)
            D_80074588 = 127;
        VSync(0);
        readFlightControls();
        stopSoundCounter(0xF2000001);
    }
}
