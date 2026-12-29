#include "types.h"

typedef struct {
    u8 pad00[0x30];
    int active;
    u8 pad34[0xD8];
    int state, field110, phase;
    u8 pad118[0x20];
    int link;
} LinkedEffect;
extern LinkedEffect *gFlightObjects[];
extern void clearOutsideRange(LinkedEffect *, int);

void checkEffectLink(LinkedEffect *obj) {
    LinkedEffect *other = gFlightObjects[obj->link];
    if (other->state && other->phase >= 2) {
        obj->active = 0;
    } else {
        clearOutsideRange(obj, 0xB000000);
    }
}
