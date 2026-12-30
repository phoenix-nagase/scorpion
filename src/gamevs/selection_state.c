#include "types.h"

extern int gPlayerModes[], gPressedButtons, gTintCounter, gDiscState0;
extern int gVersusSelections[], gPreviousChoices[], gHighlightedChoice;
extern u16 gSecondPressedButtons;
extern int gVsPreviewPitch[], gVsPreviewYaw[], gVsPreviewRoll[];
void playSoundCueAlt(int, int, int);
int abs(int);

#define SELECT_AXIS() do { v = p * 121; u = v << 3; } while (0)
#define PITCH(o) (*(int *)((u8 *)gVsPreviewPitch + (o)))
#define YAW(o) (*(int *)((u8 *)gVsPreviewYaw + (o)))
#define ROLL(o) (*(int *)((u8 *)gVsPreviewRoll + (o)))

int updateVsSelection(int side) {
    static void *const states[] = { &&choose, &&cancel, &&ready, &&exitRound, &&highlight, &&start };
    int pad[2]; /* FAKE(pad): retain the selection update frame. */
    register int p __asm__("$16") = side; /* FAKE(asm): preserve register allocation */
    register int keys __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int left __asm__("$18"); /* FAKE(asm): preserve register allocation */
    register int right __asm__("$19"); /* FAKE(asm): preserve register allocation */
    register int v __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int u __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int offset __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int sound __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int *modes __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int *base __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int *mode __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int a1 __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int a2 __asm__("$6"); /* FAKE(asm): preserve register allocation */

    left = 63;
    if (p) {
        keys = gSecondPressedButtons;
        right = 127;
    } else {
        keys = gPressedButtons;
        left = 127;
        right = 63;
    }
    v = gPlayerModes[p];
    u = v - 2;
    v = 5;
    __asm__("" : "=r"(v) : "0"(v)); /* FAKE(asm): preserve load and argument order */
    if ((unsigned)v < (unsigned)u)
        goto move; /* FAKE(goto): retain shared dispatch tails. */
    v = u << 2;
    goto **(void **)((char *)states + v); /* FAKE(goto): retain shared dispatch tails. */

choose:
    offset = p << 2;
    if (!(keys & 128) && !(keys & 32))
        goto move; /* FAKE(goto): retain shared dispatch tails. */
    if (*(int *)((char *)gVersusSelections + offset) != *(int *)((char *)gPreviousChoices + offset))
        goto move; /* FAKE(goto): retain shared dispatch tails. */
    *(int *)((char *)gPlayerModes + offset) = 4;
    playSoundCueAlt(87, left, right);
    goto animate; /* FAKE(goto): retain shared dispatch tails. */

cancel:
    u = 5;
    if (!(keys & 128) && !(keys & 32))
        goto move; /* FAKE(goto): retain shared dispatch tails. */
    gTintCounter = 0;
    gPlayerModes[p] = u;
    sound = 91;
    goto confirm; /* FAKE(goto): retain shared dispatch tails. */

ready:
    if (keys & 64) {
        gPlayerModes[p] = 2;
        playSoundCueAlt(89, left, right);
    }
    v = (p ^ 1) << 2;
    u = *(int *)((char *)gPlayerModes + v);
    modes = gPlayerModes;
    __asm__("" : "=r"(modes) : "0"(modes)); /* FAKE(asm): preserve load and argument order */
    if (u == 4) {
        v = p << 2;
        v += (int)modes;
        __asm__ volatile("" : "=r"(p), "=r"(v) : "0"(p), "1"(v)); /* FAKE(asm): preserve load and argument order */
        u = ((p ^ 1) << 2) + (int)modes;
        offset = 6;
        *(int *)u = offset;
        *(int *)v = offset;
    }
    goto animate; /* FAKE(goto): retain shared dispatch tails. */

exitRound:
    if (gTintCounter > 60)
        return 1;
    goto animate; /* FAKE(goto): retain shared dispatch tails. */

highlight:
    if (keys & 4096) {
        sound = 87;
        __asm__("" : "=r"(sound) : "0"(sound)); /* FAKE(asm): preserve load and argument order */
        v = gHighlightedChoice;
        a1 = left;
        __asm__("" : "=r"(a1) : "0"(a1)); /* FAKE(asm): preserve load and argument order */
        gHighlightedChoice = v - 1;
        playSoundCueAlt(sound, a1, right);
    }
    if (keys & 16384) {
        sound = 87;
        __asm__("" : "=r"(sound) : "0"(sound)); /* FAKE(asm): preserve load and argument order */
        v = gHighlightedChoice;
        a1 = left;
        __asm__("" : "=r"(a1) : "0"(a1)); /* FAKE(asm): preserve load and argument order */
        gHighlightedChoice = v + 1;
        playSoundCueAlt(sound, a1, right);
    }
    gHighlightedChoice &= 3;
    v = gPlayerModes[p ^ 1];
    base = gPlayerModes;
    __asm__("" : "=r"(base) : "0"(base)); /* FAKE(asm): preserve load and argument order */
    if (v < 6) {
        v = (p << 2) + (int)base;
        *(int *)v = 4;
        goto animate; /* FAKE(goto): retain shared dispatch tails. */
    }
    if (keys & 64) {
        gPlayerModes[p] = 2;
        playSoundCueAlt(89, left, right);
    }
    sound = 88;
    if (!(keys & 128) && !(keys & 32) && gPlayerModes[p ^ 1] != 7)
        goto animate; /* FAKE(goto): retain shared dispatch tails. */
    gTintCounter = 0;
    v = p << 2;
    u = 7;
    *(int *)((char *)gPlayerModes + v) = u;
confirm:
    playSoundCueAlt(sound, left, right);
    gDiscState0 = 8;
    goto animate; /* FAKE(goto): retain shared dispatch tails. */

start:
    if (gTintCounter > 40)
        return 2;
    goto animate; /* FAKE(goto): retain shared dispatch tails. */

move:
    if (keys & 4096) {
        mode = gPlayerModes + p;
        sound = 87;
        __asm__("" : "=r"(sound) : "0"(sound)); /* FAKE(asm): preserve load and argument order */
        v = *mode;
        a1 = left;
        a2 = right;
        *mode = v - 1;
        playSoundCueAlt(sound, a1, a2);
    }
    if (keys & 16384) {
        mode = gPlayerModes + p;
        sound = 87;
        __asm__("" : "=r"(sound) : "0"(sound)); /* FAKE(asm): preserve load and argument order */
        v = *mode;
        a1 = left;
        a2 = right;
        *mode = v + 1;
        playSoundCueAlt(sound, a1, a2);
    }
    gPlayerModes[p] &= 3;
animate:
    u = gPlayerModes[p];
    if (u == 4)
        goto locked; /* FAKE(goto): retain shared dispatch tails. */
    v = u < 6;
    if (!v) {
locked:
        SELECT_AXIS();
        if (abs(PITCH(u) - 768) <= 64)
            PITCH(u) = 768;
        else {
            v = p * 968;
            PITCH(v) += 64;
        }
        SELECT_AXIS();
        if (YAW(u) <= 64)
            YAW(u) = 0;
        else {
            v = p * 968;
            YAW(v) -= 64;
        }
        if (p) {
            SELECT_AXIS();
            if (abs(ROLL(u) - 3968) <= 64)
                ROLL(u) = 3968;
            else
                goto advance; /* FAKE(goto): retain shared dispatch tails. */
        } else {
            SELECT_AXIS();
            if (abs(ROLL(u) - 4224) <= 64)
                ROLL(u) = 4224;
            else
                goto advance; /* FAKE(goto): retain shared dispatch tails. */
        }
    } else {
        SELECT_AXIS();
        if (!PITCH(u) && !ROLL(u)) {
            v = YAW(u);
            PITCH(u) = 0;
            if (p)
                v += 16;
            else
                v -= 16;
            YAW(u) = v;
            v = p * 968;
            ROLL(v) = 0;
        } else {
            SELECT_AXIS();
            if (PITCH(u) <= 64)
                PITCH(u) = 0;
            else {
                v = p * 968;
                PITCH(v) -= 64;
            }
            SELECT_AXIS();
            if (ROLL(u) <= 64)
                ROLL(u) = 0;
            else {
advance:
                v = p * 968;
                ROLL(v) += 64;
            }
        }
    }
    u = p * 968;
    PITCH(u) &= 4095;
    YAW(u) &= 4095;
    ROLL(u) &= 8191;
    return 0;
}
