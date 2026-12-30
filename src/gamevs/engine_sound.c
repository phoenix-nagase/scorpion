#include "types.h"

extern int gFlightObjects[], gTerrainView[], gTerrainViewY[], gTerrainViewZ[];
extern int gTerrainPitch[], gTerrainYaw[], gTerrainRoll[], gVelocityMatrix[], gDropMatrix[];
extern int gEngineVoice, gEngineSource, gEngineDistance;
extern short gFlightSoundBank;
extern int gsLengthRoot(int);
extern void projectFlightPoint(void *, void *);
extern void buildObjectRotation(void *, void *);
extern void gsTransposeMatrix(void *, void *);
extern void gsLoadRotation(void *), SetTransMatrix(void *);
extern void setScaledVoiceVolume(int, int, int);
extern void setVoicePitch(int, int, int, int, int, int, int);

void updateEngineSound(int side) {
    register int i __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register int *matrix __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register int view __asm__("$17") = side; /* FAKE(asm): preserve register allocation */
    register int distance __asm__("$18"); /* FAKE(asm): preserve register allocation */
    register int yOffset __asm__("$19"); /* FAKE(asm): preserve register allocation */
    register int xOffset __asm__("$20"); /* FAKE(asm): preserve register allocation */
    register int objects __asm__("$21"); /* FAKE(asm): preserve register allocation */
    register int nearest __asm__("$22"); /* FAKE(asm): preserve register allocation */
    register int value __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int temp __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int a __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int b __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int c __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register int d __asm__("$7"); /* FAKE(asm): preserve register allocation */
    s16 pos[4], screen[4];
    int rotation[8];

    __asm__ volatile("" : "=r"(view) : "0"(view)); /* FAKE(asm): preserve load and argument order */
    value = view * 7;
    temp = value * 28;
    __asm__ volatile("" : "=r"(view) : "0"(view)); /* FAKE(asm): preserve load and argument order */
    value = *(int *)((u8 *)gTerrainPitch + temp);
    a = 360;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    pos[0] = value / a;
    pos[1] = *(int *)((u8 *)gTerrainYaw + temp) / a;
    value = *(int *)((u8 *)gTerrainRoll + temp) / a;
    matrix = rotation;
    b = (int)matrix;
    a = (int)pos;
    __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
    pos[2] = value;
    buildObjectRotation((void *)a, (void *)b);
    gsTransposeMatrix(matrix, gVelocityMatrix);
    nearest = -1;
    gsLoadRotation(gVelocityMatrix);
    distance = 8192;
    SetTransMatrix(gDropMatrix);
    i = 1;
    objects = (int)gFlightObjects;
    value = view * 7;
    xOffset = value * 7;
    __asm__ volatile("" : "=r"(view) : "0"(view)); /* FAKE(asm): preserve load and argument order */
    value = view * 7;
    yOffset = value * 7;
    do {
        value = i << 2;
        value += objects;
        temp = *(int *)value;
        value = *(int *)(temp + 48);
        if (!value || value >= 4) continue;
        value = xOffset << 2;
        temp = *(int *)(temp + 72);
        value = *(int *)((u8 *)gTerrainView + value);
        temp -= value;
        __asm__ volatile("" : "=r"(i) : "0"(i)); /* FAKE(asm): preserve load and argument order */
        value = i << 2;
        pos[0] = temp / 4096;
        value += objects;
        value = *(int *)value;
        a = *(int *)(value + 76);
        temp = yOffset << 2;
        value = *(int *)((u8 *)gTerrainViewY + temp);
        a -= value;
        value = i << 2;
        a /= 4096;
        pos[1] = a;
        value += objects;
        a = *(int *)value;
        value = view * 7;
        temp = value * 28;
        value = *(int *)((u8 *)gTerrainViewZ + temp);
        a = *(int *)(a + 80);
        a -= value;
        if (a < 0)
            a += 4095;
        c = pos[0];
        b = pos[1];
        a >>= 12;
        pos[2] = a;
        temp = __builtin_abs(c);
        value = __builtin_abs(b);
        temp += value;
        value = a << 16;
        a = value >> 16;
        value = __builtin_abs(a);
        temp += value;
        value = 0xafff;
        if (temp > value) continue;
        temp = c * c;
        __asm__("nop\n\tnop" : "=r"(temp) : "0"(temp)); /* FAKE(asm): retain padding after mflo */
        value = b * b;
        __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
        a *= a;
        __asm__("nop" : "=r"(a) : "0"(a)); /* FAKE(asm): retain padding after mflo */
        temp += value;
        b = gsLengthRoot(temp + a);
        if (b < distance) {
            nearest = i;
            distance = b;
        }
    } while (++i < 65);
    if (distance < 8192) {
        value = 8191;
        i = value - distance;
        projectFlightPoint(pos, screen);
        c = screen[0] - 160;
        value = c < -511;
        if (value) { __asm__ volatile("" : : : "$2"); c = -511; } /* FAKE(asm): preserve load and argument order */
        else if (c >= 512) c = 511;

        value = 512;
        if (c < 0) {
            c += 512;
            value = c << 12;
            temp = 16383;
            __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
            c = value / temp;
            b = 128;
        } else {
            b = value - c;
            temp = b << 12;
            value = 16383;
            __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
            c = 128;
            b = temp / value;
        }
        b *= i;
        __asm__("nop" : "=r"(b) : "0"(b)); /* FAKE(asm): retain padding after mflo */
        value = 8191;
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
                b = gFlightSoundBank;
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
