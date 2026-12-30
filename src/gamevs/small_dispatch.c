#include "types.h"

typedef struct {
    u8 pad00[0x30];
    int kind;
    u8 rest[0xf4];
} VsSmallObject;

extern VsSmallObject gSmallObjects[];
void updateVsProjectile(VsSmallObject *);
void updateShadow(VsSmallObject *);

void dispatchVsSmallObjects(void) {
    int i;
    for (i = 0; i < 16; i++) {
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        switch (gSmallObjects[i].kind) {
        case 1:
            updateVsProjectile(&gSmallObjects[i]);
            break;
        case 2:
            updateShadow(&gSmallObjects[i]);
            break;
        }
    }
}
