#include "escort.h"

void createMovingTrail(Escort *);
void createObjectGlow(Escort *);
void queuePositionedSound(int *, int);
void updateFlightAngles(int *, int *);

int spinDownPilot(Escort *obj) {
    int result = 0;
    switch (obj->stateC) {
    case 0:
        obj->pad120[6] = 100;
        obj->pad68[2] = 0;
        obj->pad68[1] = 0;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        obj->pad68[3] = 0x4000;
        __asm__ volatile("" : : : "$4", "memory"); /* FAKE(asm): reload object fields */
        createMovingTrail(obj);
        queuePositionedSound(&obj->x, 5);
        obj->health = -1;
        obj->stateC++;
        /* fall through */
    case 1:
        if (obj->pad120[6] < 84 && !(obj->pad120[6] & 3))
            createObjectGlow(obj);
        if (obj->pad120[6] < 90) {
            result |= 8;
            obj->pad68[6] += 512;
        }
        updateFlightAngles(&obj->pitch, &obj->pad68[1]);
        if (obj->pad120[6] <= 0 || obj->y >= 0)
            obj->stateC++;
        obj->pad120[6]--;
        break;
    case 2:
        obj->active = 0;
        __asm__ volatile("" : : : "$4", "memory"); /* FAKE(asm): reload object fields */
        createMovingTrail(obj);
        queuePositionedSound(&obj->x, 5);
        obj->stateC = 0;
        obj->pad68[1] = 0;
        obj->pad68[3] = 0;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        return 0;
    }
    return result | 1;
}
