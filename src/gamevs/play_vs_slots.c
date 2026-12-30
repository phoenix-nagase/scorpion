typedef struct {
    int active, x, y, z, pad, cue;
} VsSoundSlot;

extern VsSoundSlot gSoundSlots[];
extern int gSoundCues[][2];
extern int gTerrainView[], gTerrainViewY[], gTerrainViewZ[];
int gsLengthRoot(int);
int abs(int);
void playPackedCue(int, int, int, int);

void playVsSoundSlots(int channel) {
    register int i __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register int side __asm__("$17") = channel; /* FAKE(asm): preserve register allocation */
    register int right __asm__("$18"); /* FAKE(asm): preserve register allocation */
    register int left __asm__("$19"); /* FAKE(asm): preserve register allocation */
    register int rowY __asm__("$20"); /* FAKE(asm): preserve register allocation */
    register int rowX __asm__("$21"); /* FAKE(asm): preserve register allocation */
    register int x __asm__("$7"); /* FAKE(asm): preserve register allocation */
    register int y __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int z __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int value __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int tmp __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int volume __asm__("$6"); /* FAKE(asm): preserve register allocation */

    if (side) {
        left = 16384;
        right = 128;
    } else {
        left = 128;
        right = 16384;
    }
    i = 0;
    value = side * 7;
    rowX = value * 7;
    __asm__("" : "=r"(side) : "0"(side)); /* FAKE(asm): preserve load and argument order */
    value = side * 7;
    rowY = value * 7;
    __asm__("" : "=r"(side) : "0"(side)); /* FAKE(asm): preserve load and argument order */
    for (; i < 16; i++) {
        __asm__ volatile("" : : : "$2"); /* FAKE(asm): preserve load and argument order */
        if (!gSoundSlots[i].active)
            continue;
        tmp = gSoundSlots[i].x;
        value = gTerrainView[rowX];
        x = tmp - value;
        if (x < 0)
            x += 8191;
        x >>= 13;
        z = gSoundSlots[i].y;
        __asm__("" : "=r"(z) : "0"(z) : "$3"); /* FAKE(asm): preserve load and argument order */
        tmp = rowY * 4;
        value = *(int *)((char *)gTerrainViewY + tmp);
        y = z - value;
        if (y < 0)
            y += 8191;
        y >>= 13;
        z = i * 24;
        value = side * 7;
        tmp = value * 7;
        z = ((VsSoundSlot *)((char *)gSoundSlots + z))->z;
        value = gTerrainViewZ[tmp];
        z -= value;
        if (z < 0)
            z += 8191;
        z >>= 13;
        if (abs(x) + abs(y) + abs(z) < 0xB000) {
            tmp = x * x;
            __asm__("nop\n\tnop" : "=r"(tmp) : "0"(tmp)); /* FAKE(asm): retain padding after mflo */
            __asm__ volatile("" : : : "$2"); /* FAKE(asm): preserve load and argument order */
            value = y * y;
            __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
            z *= z;
            __asm__("nop" : "=r"(z) : "0"(z)); /* FAKE(asm): retain padding after mflo */
            tmp += value;
            x = gsLengthRoot(tmp + z) * 2;
            if (x < 16384) {
                x ^= 16383;
                volume = x / left;
                x /= right;
                value = gSoundSlots[i].cue;
                playPackedCue(gSoundCues[value][0], gSoundCues[value][1], volume, x);
            }
        }
        if (side)
            gSoundSlots[i].active = 0;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    }
}
