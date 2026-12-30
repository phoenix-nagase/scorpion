#include "escort.h"

int updateTracking(Escort *, Escort *);
void getAimAngles(int *, int *, int *);
int abs(int);
int biosRand(void);
int turnManeuver(Escort *, int, int);

int updateTracking(Escort *obj, Escort *target) {
    int angles[2];
    int result = 0;
    /* FAKE(asm): preserve the original register allocation */
    register int speed __asm__("$2");
    int divisor, value;
    /* FAKE(asm): reuse the speed register for the divisor. */
    register int factor __asm__("$2");

    switch (obj->stateC) {
    case 0:
        getAimAngles(&obj->x, &target->x, angles);
        if (abs(angles[1]) < 12) {
            result = 6;
            break;
        }
        if (abs(angles[1]) > 1024) {
            value = biosRand();
            divisor = 327;
            __asm__("" : "=r"(divisor) : "0"(divisor)); /* FAKE(asm): preserve load and argument order */
            value /= divisor;
            divisor = 100;
            __asm__("" : "=r"(divisor) : "0"(divisor)); /* FAKE(asm): preserve load and argument order */
            if (value % divisor < 30) {
                if (angles[1] < 0)
                    angles[1] += 4096;
                else
                    angles[1] -= 4096;
            }
        }
        if (abs(angles[1]) >= 1024)
            speed = 100;
        else if (abs(angles[1]) < 135)
        {
            __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
            speed = 15;
        }
        else {
            factor = 127;
            __asm__("" : "=r"(factor) : "0"(factor)); /* FAKE(asm): preserve load and argument order */
            speed = ((abs(angles[1]) - 148) / factor) * 10 + 40;
        }
        obj->pad148[5] = speed;
        {
            int angle = angles[1];
            __asm__("" : "=r"(angle) : "0"(angle)); /* FAKE(asm): preserve load and argument order */
            divisor = 2913;
            __asm__("" : "=r"(divisor) : "0"(divisor)); /* FAKE(asm): preserve load and argument order */
            obj->pad148[4] = (angle << 8) / divisor;
        }
        obj->stateC++;
        break;
    case 1:
        if (turnManeuver(obj, obj->pad148[4], obj->pad148[5])) {
            obj->savedPitch = obj->pitch;
            obj->savedYaw = obj->yaw;
            obj->savedRoll = obj->roll;
            obj->stateC = 0;
            result = 6;
        }
        break;
    default:
        obj->stateC = 0;
    }
    return result;
}
