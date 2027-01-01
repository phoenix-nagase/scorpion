#include "types.h"

extern int gFlightObjects[], gTerrainView[], gMissionMode, gTextTableIndex, gMissionField1C;
extern int gEngineVoice, gEngineSource, gEngineDistance;
extern short gFlightBank;
extern int gsLengthRoot(int);
extern void playPositionedSounds(void), projectFlightPoint(int, int);
extern void setScaledVoiceVolume(int, int, int);
extern void setVoicePitch(int, int, int, int, int, int, int);

void updateEngineSound(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int i __asm__("$16");
    register int view __asm__("$17");
    register int distance __asm__("$18");
    register int nearest __asm__("$19");
    register int objects __asm__("$20");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");
    register int d __asm__("$7");
    s16 pos[4], screen[4];
    volatile int pad[8]; /* FAKE(pad): retain the original frame */

    playPositionedSounds();
    nearest = -1;
    distance = 8192;
    i = 1;
    objects = (int)gFlightObjects;
    view = (int)gTerrainView;
    __asm__("" : "=r"(objects), "=r"(view) : "0"(objects), "1"(view)); /* FAKE(asm): preserve load and argument order */
    do {
        value = i << 2;
        value += objects;
        a = *(int *)value;
        value = *(int *)(a + 48);
        if (!value || value >= 4) continue;
        value = *(int *)(a + 72);
        temp = *(int *)view;
        b = (value - temp) >> 12;
        value = *(int *)(a + 76);
        temp = *(int *)(view + 4);
        c = (value - temp) >> 12;
        value = *(int *)(a + 80);
        temp = *(int *)(view + 8);
        a = (value - temp) >> 12;
        temp = __builtin_abs(b);
        value = __builtin_abs(c);
        temp += value;
        value = __builtin_abs(a);
        temp += value;
        value = 0xafff;
        if (temp > value) continue;
        temp = b * b;
        __asm__("nop\n\tnop" : "=r"(temp) : "0"(temp)); /* FAKE(asm): retain padding after mflo */
        value = c * c;
        __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
        a *= a;
        __asm__("nop" : "=r"(a) : "0"(a)); /* FAKE(asm): retain padding after mflo */
        temp += value;
        b = gsLengthRoot(temp + a);
        if (b < distance) {
            nearest = i;
            distance = b;
        }
    } while (++i < 64);
#ifdef REGION_JPN
    if (distance < 8192) {
#else
    if (!gMissionMode && distance < 8192) {
#endif
        a = nearest << 2;
        value = (int)gFlightObjects;
        a += value;
        value = *(int *)a;
        b = (int)gTerrainView;
        __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
        temp = *(int *)b;
        value = *(int *)(value + 72);
        pos[0] = (value - temp) >> 12;
        value = *(int *)a;
        temp = *(int *)(b + 4);
        value = *(int *)(value + 76);
        pos[1] = (value - temp) >> 12;
        value = *(int *)a;
        temp = *(int *)(b + 8);
        value = *(int *)(value + 80);
        a = (int)pos;
        b = (int)screen;
        __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
        pos[2] = (value - temp) >> 12;
        value = 8191;
        i = value - distance;
        projectFlightPoint(a, b);
        if (gTextTableIndex) screen[1] -= 240;
        c = screen[0] - 160;
        if (c < -511) c = -511;
        else if (c > 511) c = 511;
        value = 512;
        if (c < 0) {
            c += 512;
            temp = c << 12;
            value = 16383;
            __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
            c = temp / value;
            b = 128;
            if (gMissionField1C) b = c;
        } else {
            b = value - c;
            temp = b << 12;
            value = 16383;
            __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
            b = temp / value;
            c = 128;
            if (gMissionField1C) c = b;
        }
        b *= i;
        __asm__("nop" : "=r"(b) : "0"(b)); /* FAKE(asm): retain padding after mflo */
        value = 16383;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        b /= value;
        c *= i;
        __asm__("nop\n\tnop" : "=r"(c) : "0"(c)); /* FAKE(asm): retain padding after mflo */
        c /= value;
        setScaledVoiceVolume(gEngineVoice, b, c);
        if (gEngineSource == nearest) {
            value = gEngineDistance - distance;
            temp = value << 2;
            pos[1] = temp;
            value <<= 18;
            temp = value >> 16;
            value = __builtin_abs(temp);
            if (value >= 8192) pos[1] = temp > 0 ? 8191 : -8191;
            setVoicePitch(a, b, c, d, 106, ({
                value = pos[1];
                b = gFlightBank;
                c = 1;
                if (value < 0) value += 127;
                value = (value >> 7) + 53;
            }), ({
                value = (u16)pos[1];
                a = gEngineVoice;
                d = 53;
                __asm__("" : : "r"(a), "r"(d)); /* FAKE(asm): preserve load and argument order */
                value &= 127;
            }));
        }
        gEngineSource = nearest;
        gEngineDistance = distance;
    } else setScaledVoiceVolume(gEngineVoice, 0, 0);
}
