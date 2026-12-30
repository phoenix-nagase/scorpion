#include "types.h"

typedef struct {
    int pad00[16], selector, pad44[6];
    u8 r, g, b, pad5F[45], state;
} VsSelectionItem;

extern u16 gSecondPressedButtons, gSecondFlightButtons;
extern int gPressedButtons, gFlightButtons, gPlayerModes[], gVersusFlags;
extern int gVersusSelections[], gPreviousChoices[];
void playSoundCueAlt(int, int, int);

void animateSelectionTint(VsSelectionItem *arg) {
    register VsSelectionItem *obj __asm__("$16") = arg; /* FAKE(asm): preserve register allocation */
    register int value __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int tmp __asm__("$3"); /* FAKE(asm): preserve register allocation */
    int side, pressed;
    register int left __asm__("$20"); /* FAKE(asm): preserve register allocation */
    register int right __asm__("$19"); /* FAKE(asm): preserve register allocation */
    register int sound __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int pan __asm__("$6"); /* FAKE(asm): preserve register allocation */
    int held;

    value = obj->selector;
    side = value >> 4;
    if (side) {
        left = 63;
        pressed = gSecondPressedButtons;
        held = gSecondFlightButtons;
        right = 127;
    } else {
        left = 127;
        right = 63;
        pressed = gPressedButtons;
        held = gFlightButtons;
    }
    if (gPlayerModes[side]) {
        value = 64;
        goto tint; /* FAKE(goto): retain shared dispatch tails. */
    }
    tmp = obj->state;
    if (tmp == 1) goto choose; /* FAKE(goto): retain shared dispatch tails. */
    if (tmp < 2) {
        if (!tmp) goto init; /* FAKE(goto): retain shared dispatch tails. */
        return;
    }
    if (tmp == 2) goto blink; /* FAKE(goto): retain shared dispatch tails. */
    if (tmp != 3) return;
    __asm__ volatile("" : : : "$2"); /* FAKE(asm): preserve load and argument order */
    goto wait; /* FAKE(goto): retain shared dispatch tails. */
init:
        if (obj->selector & 15) {
            __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
            obj->state = 2;
        }
        else
            obj->state = 1;
        return;
choose:
        if (gVersusSelections[side] == gPreviousChoices[side]) {
            if (pressed & 0x8000) {
                gVersusSelections[side]--;
                playSoundCueAlt(87, left, right);
            }
            if (pressed & 0x2000) {
                tmp = (int)&gVersusSelections[side];
                sound = 87;
                value = *(int *)tmp;
                __asm__("" : "=r"(value) : "0"(value), "r"(sound) : "$5", "$6"); /* FAKE(asm): preserve load and argument order */
                held = left;
                pan = right;
                __asm__("" : "=r"(value) : "0"(value), "r"(held), "r"(pan)); /* FAKE(asm): preserve load and argument order */
                *(int *)tmp = value + 1;
                playSoundCueAlt(sound, held, pan);
            }
        }
        if (gVersusFlags & 1)
            gVersusSelections[side] &= 31;
        else
            gVersusSelections[side] &= 15;
        value = 128;
        goto tint; /* FAKE(goto): retain shared dispatch tails. */
blink:
        if (pressed & 0xA000) {
            int mask;
            mask = (obj->selector & 15) == 1 ? 0x8000 : 0x2000;
            value = held & mask;
            if (value) {
                __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
                value = 64;
            } else value = 128;
            obj->r = obj->g = obj->b = value;
            obj->state++;
            return;
        }
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = 128;
        goto tint; /* FAKE(goto): retain shared dispatch tails. */
wait:
        if (gVersusSelections[side] == gPreviousChoices[side])
            {
                value = obj->state;
                value += 255;
                obj->state = value;
            }
        return;
tint:
        obj->r = obj->g = obj->b = value;
}
