#include "versus.h"

extern int gHighlightedChoice;
extern int gPlayerModes[2], gTintCounter;

void tintSelection(VersusSprite *sprite) {
    register VersusSprite *s __asm__("$4") = sprite; /* FAKE(asm): preserve the sprite pointer */
    int tick, scale;
    register int brightness __asm__("$2"); /* FAKE(asm): preserve the tint register */

    if (gPlayerModes[0] == 6 && gPlayerModes[1] == gPlayerModes[0]) {
        s->spriteIndex = (s->packedId >> 8) & 15;
        __asm__ volatile("# sprite" ::: "memory"); /* FAKE(asm): load the ID again after updating the index */
        brightness = s->packedId & 15;

        if (gHighlightedChoice == brightness) brightness = 128;
        else brightness = 64;
        goto tint; /* FAKE(goto): share the tint stores */
    } else if (gPlayerModes[0] == 7 || gPlayerModes[1] == 7) {
        s->spriteIndex = (s->packedId >> 8) & 15;
        __asm__ volatile("# sprite" ::: "memory"); /* FAKE(asm): load the ID again after updating the index */
        if (gHighlightedChoice == (s->packedId & 15)) {
            tick = gTintCounter & 7;
            if (gTintCounter & 8) {
                __asm__ volatile("# tick" : "=r"(tick) : "0"(tick)); /* FAKE(asm): keep the xor inside the branch */
                scale = (tick ^ 7) * 8;
            } else scale = tick * 8;
            brightness = scale + 64;
        } else brightness = 64;
tint:
        __asm__("" : : "r"(brightness)); /* FAKE(asm): merge both paths through v0 */
        s->b = brightness;
        s->g = brightness;
        s->r = brightness;
        return;
    }
    s->spriteIndex = 0;
}
