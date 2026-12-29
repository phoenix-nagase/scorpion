#include "flight_object.h"

void releaseLinkedObject(VersusFlightObject *obj) {
    VersusFlightObject *other;
    if (obj->target >= 0) {
        other = gFlightObjects[obj->target];
        if (other->child == obj->index) {
            other->child = -1;
        }
    }
    other = gFlightObjects[obj->parent];
    if (other->active == 1 && other->count != 0) {
        other->count--;
    }
    obj->active = 0;
    __asm__(""); /* FAKE(asm): keep the sentinel load after the active flag store */
    obj->target = -1;
    obj->health = -1;
}
