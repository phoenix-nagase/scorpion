#include "frame_timing.h"
#include "types.h"

extern int gTextTableIndex, gWarningTimer, gEngineVoice, gAimTable;
extern u8 gTextOrderTables[], gEffects[], gFlightPackets[][0x20000], gTransitionImage[];
extern void MoveImage(s16 *, int, int), loadTexture(int), gsSetWorkBase(int);
extern u8 *unpackFlight(u8 *, u8 *);
extern int GetTPage(int, int, int, int), gsActiveBuffer(void), readSoundCounter(int);
extern void setScaledVoiceVolume(int, int, int), gsClearOT(int, int, int), GsSortSprite(int, int, int);
extern void DrawSync(int), VSync(int), stopSoundCounter(int), readFlightControls(void);
extern void updateDiscTrack(void), gsSwapBuffers(void), gsSortClear(int, int, int, int), gsDrawOT(int);

#define BYTE(base, off) (*(u8 *)((int)(base) + (off)))
#define HALF(base, off) (*(u16 *)((int)(base) + (off)))
#define WORD(base, off) (*(int *)((int)(base) + (off)))

void showMissionTransition(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int ptr __asm__("$16");
    register int i __asm__("$17");
    register int sprites __asm__("$18");
    register int layout __asm__("$19");
    register int tables __asm__("$20");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");
    register int d __asm__("$7");
    s16 rect[4];
    s16 data[5][10] = {
        {160, 240, 0, 0, -160, -120, 0, 494, 0, 16},
        {160, 240, 32, 0, 0, -120, 0, 494, 0, 16},
        {160, 240, 0, 0, -160, -120, 0, 494, 128, 256},
        {160, 240, 32, 0, 0, -120, 0, 494, 128, 256},
        {128, 32, 80, 224, -120, -40, 208, 480, 0, 1}
    };

    value = gTextTableIndex;
    rect[0] = 0;
    if (value) rect[1] = 0;
    else rect[1] = 240;
    rect[2] = 320;
    rect[3] = 240;
    MoveImage(rect, 512, 256);
    unpackFlight(gTransitionImage, (u8 *)0x80122000);
    loadTexture(0x80122000);
    i = 0;
    do {
        temp = (i << 2) + i;
        value = (temp << 3) + i;
        ptr = value << 2;
        temp <<= 2;
        a = (int)data;
        a += temp;
        __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
        HALF(gEffects, ptr + 80) = HALF(a, 0);
        HALF(gEffects, ptr + 82) = HALF(a, 2);
        BYTE(gEffects, ptr + 86) = BYTE(a, 4);
        BYTE(gEffects, ptr + 87) = BYTE(a, 6);
        HALF(gEffects, ptr + 76) = HALF(a, 8);
        HALF(gEffects, ptr + 78) = HALF(a, 10);
        HALF(gEffects, ptr + 88) = HALF(a, 12);
        HALF(gEffects, ptr + 90) = HALF(a, 14);
        value = BYTE(a, 16);
        temp = (int)gEffects;
        temp = ptr + temp;
        BYTE(temp, 94) = value;
        BYTE(temp, 93) = value;
        BYTE(gEffects, ptr + 92) = value;
        if (i < 2) {
            WORD(gEffects, ptr + 72) = 0x51000000;
            c = i << 6;
            a = 1;
            b = 0;
            c += 320;
            goto page; /* FAKE(goto): preserve the shared control path */
        }
        if (i < 4) {
            ptr = (i << 2) + i;
            ptr = (ptr << 3) + i;
            ptr <<= 2;
            WORD(gEffects, ptr + 72) = 0x02000000;
            c = i & 1;
            c <<= 7;
            a = 2;
            b = 0;
            c += 512;
page:
            HALF(gEffects, ptr + 84) = GetTPage(a, b, c, 256);
        } else {
            value = (i << 2) + i;
            value = (value << 3) + i;
            value <<= 2;
            WORD(gEffects, value + 72) = 0;
            temp = 5;
            HALF(gEffects, value + 84) = temp;
        }
    } while (++i < 5);
    gWarningTimer = TRANSITION_DURATION;
    setScaledVoiceVolume(gEngineVoice, 0, 0);
    value = gWarningTimer;
    if (value) {
        layout = (int)data;
        tables = (int)gTextOrderTables;
        ptr = (int)gEffects + 422;
        __asm__("" : "=r"(ptr) : "0"(ptr)); /* FAKE(asm): preserve load and argument order */
        sprites = (int)gEffects + 72;
        do {
            value = gsActiveBuffer();
            gTextTableIndex = value;
            value <<= 17;
            a = (int)gFlightPackets;
            gsSetWorkBase(value + a);
            value = gTextTableIndex;
            a = 0;
            __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
            c = (value << 2) + value;
            c <<= 2;
            c += tables;
            gAimTable = c;
            gsClearOT(a, 0, c);
            if (BYTE(ptr, 0)) {
                value = BYTE(ptr, 164);
                value += 252;
                BYTE(ptr, 164) = value;
                BYTE(ptr, 163) = value;
                BYTE(ptr, 162) = value;
                BYTE(ptr, 0) = value;
                BYTE(ptr, -1) = value;
                BYTE(ptr, -2) = value;
            } else {
                WORD(sprites, 164) = 0x1000000;
                WORD(sprites, 0) = 0x1000000;
            }
            if (BYTE(ptr, 0) < 96 && BYTE(ptr, -328) < 128) {
                value = BYTE(ptr, -164);
                value += 4;
                BYTE(ptr, -164) = value;
                BYTE(ptr, -165) = value;
                BYTE(ptr, -166) = value;
                BYTE(ptr, -328) = value;
                BYTE(ptr, -329) = value;
                BYTE(ptr, -330) = value;
            }
            __asm__(""); /* FAKE(asm): preserve load and argument order */
            value = gWarningTimer;
            __asm__("" : : "r"(value) : "$17"); /* FAKE(asm): preserve load and argument order */
            i = 0;
            if (value < TRANSITION_FADE) {
                b = gAimTable;
                c = data[4][9];
                GsSortSprite((int)gEffects + 728, b, c);
                temp = (int)gEffects + 750;
                __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
                if (BYTE(temp, 0) < 128) {
                    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
                    value = BYTE(temp, 0);
                    value += 2;
                    BYTE(temp, 0) = value;
                    BYTE(temp, -1) = value;
                    BYTE(temp, -2) = value;
                }
            }
            do {
                value = (i << 2) + i;
                a = (value << 3) + i;
                value <<= 2;
                value = layout + value;
                b = gAimTable;
                c = *(s16 *)(value + 18);
                a <<= 2;
                GsSortSprite(a + sprites, b, c);
            } while (++i < 4);
            DrawSync(0);
            i = readSoundCounter(0xf2000001);
            if (i < FRAME_EARLY) {
wait:
                if (readSoundCounter(0xf2000001) < FRAME_WAIT) goto wait; /* FAKE(goto): preserve the shared control path */
                goto sync; /* FAKE(goto): preserve the shared control path */
            }
            value = i - FRAME_WINDOW;
            if ((unsigned)value >= 91) {
sync:
                VSync(0);
            }
            stopSoundCounter(0xf2000001);
            readFlightControls();
            updateDiscTrack();
            gsSwapBuffers();
            a = 0;
            __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
            value = gTextTableIndex;
            b = 0;
            c = 0;
            __asm__("" : "=r"(b), "=r"(c) : "0"(b), "1"(c)); /* FAKE(asm): preserve load and argument order */
            d = (value << 2) + value;
            d <<= 2;
            gsSortClear(a, b, c, d + tables);
            value = gTextTableIndex;
            a = (value << 2) + value;
            a <<= 2;
            gsDrawOT(a + tables);
            value = --gWarningTimer;
        } while (value);
    }
}
