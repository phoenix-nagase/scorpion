#include "types.h"

typedef struct {
    int pad00[16], selector, pad44[6];
    u8 r, g, b, pad5F[45], state;
} VsSelectionItem;

extern u16 gSecondPressedButtons, gSecondFlightButtons;
extern int gPressedButtons, gFlightButtons, gPlayerModes[], gVersusFlags;
extern int gVersusSelections[], gPreviousChoices[];
void playSoundCueAlt(int, int, int);
extern int gVsGaugeLevels[];

void animateSelectionFade(VsSelectionItem *arg) {
    register VsSelectionItem *obj __asm__("$16") = arg; /* FAKE(asm): preserve register allocation */
    register int value __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int tmp __asm__("$3"); /* FAKE(asm): preserve register allocation */
    int side, pressed;
    register int left __asm__("$20"); /* FAKE(asm): preserve register allocation */
    register int right __asm__("$19"); /* FAKE(asm): preserve register allocation */
    register int sound __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int pan __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register int held __asm__("$5"); /* FAKE(asm): preserve register allocation */

    value = obj->selector;
    side = value >> 4;
    if (side) {
        left = 63;
        pressed = gSecondPressedButtons;
        right = 127;
    } else {
        pressed = gPressedButtons;
        left = 127;
        right = 63;
    }
    if (gPlayerModes[side] == 1) {
        if (!(obj->selector & 15)) {
            if (pressed & 0x8000) {
                gVsGaugeLevels[side]--;
                playSoundCueAlt(87, left, right);
            }
            if (pressed & 0x2000) {
                tmp = (int)&gVsGaugeLevels[side];
                sound = 87;
                value = *(int *)tmp;
                __asm__("" : "=r"(value) : "0"(value), "r"(sound) : "$5", "$6"); /* FAKE(asm): preserve load and argument order */
                held = left;
                pan = right;
                __asm__("" : "=r"(value) : "0"(value), "r"(held), "r"(pan)); /* FAKE(asm): preserve load and argument order */
                *(int *)tmp = value + 1;
                playSoundCueAlt(sound, held, pan);
            }
            if (gVsGaugeLevels[side] > 2)
                gVsGaugeLevels[side] = 2;
            if (gVsGaugeLevels[side] < 0)
                gVsGaugeLevels[side] = 0;
        }
        value = side << 2;
        tmp = *(int *)((char *)gVsGaugeLevels + value);
        value = obj->selector;
        tmp++;
        value &= 15;
        if (value < tmp) {
            value = 128;
            obj->b = value;
            goto rest; /* FAKE(goto): retain shared dispatch tails. */
        }
    } else {
        value = side << 2;
        tmp = *(int *)((char *)gVsGaugeLevels + value);
        value = obj->selector;
        tmp++;
        value &= 15;
        if (value < tmp) {
            value = 64;
            goto dim; /* FAKE(goto): retain shared dispatch tails. */
        }
    }
    obj->r = obj->g = obj->b = 0;
    return;
dim:
    obj->b = value;
rest:
    obj->r = obj->g = value;
}
