#include "types.h"

typedef struct {
    u8 pad00[0x30];
    int kind;
    u8 rest[0x70];
} VsEffect;

extern VsEffect gEffects[];
void updateTrailEmitter(VsEffect *);
void updateFlash(VsEffect *);
void updateDriftingEffect(VsEffect *);
void updateGlow(VsEffect *);

void dispatchVsEffects(void) {
    int i;
    for (i = 0; i < 64; i++) {
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        switch (gEffects[i].kind) {
        case 1:
            updateTrailEmitter(&gEffects[i]);
            break;
        case 2:
            updateFlash(&gEffects[i]);
            break;
        case 3:
            updateDriftingEffect(&gEffects[i]);
            break;
        case 4:
            updateGlow(&gEffects[i]);
            break;
        }
    }
}
