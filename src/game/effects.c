#include "effect.h"

extern Effect gEffects[];
extern void updateTrailEffect(Effect *);
extern void updateFlash(Effect *);
extern void updateDriftingEffect(Effect *);
extern void updateGlow(Effect *);
extern void updateDebris(Effect *);

void updateEffects(void) {
    static void *const states[] = {
        &&trail, &&flash, &&drift, &&glow, &&debris,
    };
    /* FAKE(asm): preserve the original register allocation */
    register int state __asm__("$3"), index __asm__("$2");
    register int offset __asm__("$4");
    register int i __asm__("$16") = 0;
    register Effect *base __asm__("$17") = gEffects;
    __asm__("" : "=r"(base) : "0"(base)); /* FAKE(asm): preserve load and argument order */

    for (; i < 96; i++) {
        index = gEffects[i].active;
        state = index - 1;
        index = 4;
        __asm__("" : "=r"(index) : "0"(index)); /* FAKE(asm): preserve load and argument order */
        if ((unsigned)state > (unsigned)index) continue;
        index = state << 2;
        goto **(void **)((char *)states + index); /* FAKE(goto): reproduce the indexed state dispatch */
    trail:
        offset = i * sizeof(*base);
        updateTrailEffect((Effect *)(offset + (int)base));
        continue;
    flash:
        offset = i * sizeof(*base);
        updateFlash((Effect *)(offset + (int)base));
        continue;
    drift:
        offset = i * sizeof(*base);
        updateDriftingEffect((Effect *)(offset + (int)base));
        continue;
    glow:
        offset = i * sizeof(*base);
        updateGlow((Effect *)(offset + (int)base));
        continue;
    debris:
        offset = i * sizeof(*base);
        updateDebris((Effect *)(offset + (int)base));
    }
}
