#include "escort.h"

int biosRand(void);
int turnManeuver(Escort *, int, int);
int waitFrames(Escort *, int);

int patrolSquare(Escort *obj) {
    int result = 0;
    int direction;
    switch (obj->stateC) {
    case 0:
        direction = biosRand();
        if (direction < 0)
            direction += 16383;
        direction >>= 14;
        if (direction == direction / 2 * 2)
            obj->pad148[4] = -90;
        else
            obj->pad148[4] = 90;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        obj->pad120[5] = 4;
        obj->stateC++;
        /* fall through */
    case 1:
        {
            int angle = obj->pad148[4];
            __asm__("" : "=r"(angle) : "0"(angle) : "$4"); /* FAKE(asm): preserve load and argument order */
            if (turnManeuver(obj, angle, 100)) {
                result = 6;
                obj->stateC++;
            }
        }
        break;
    case 2:
        if (waitFrames(obj, 90)) {
            obj->stateC = 1;
            result = 2;
            if (!--obj->pad120[5])
                obj->stateC = 0;
        }
        result |= 4;
        break;
    default:
        obj->stateC = 0;
    }
    return result | 1;
}
