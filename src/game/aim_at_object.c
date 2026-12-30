#include "escort.h"

void getAimAngles(int *, int *, int *);
int abs(int);
void updateFlightAngles(int *, int *);

int aimAtObject(Escort *obj, Escort *target) {
    int angles[2];
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    getAimAngles(&obj->x, &target->x, angles);
    obj->pad68[3] = 0;
    obj->pad68[2] = 0;
    obj->pad68[1] = 0;
    if (abs(angles[1]) <= 10)
        obj->pad68[2] = 0;
    else {
        if (angles[1] < 0)
            obj->pad68[2] = -3072;
        else
            obj->pad68[2] = 3072;
        __asm__ volatile("" : : : "$5", "memory"); /* FAKE(asm): reload object fields */
        updateFlightAngles(&obj->pitch, &obj->pad68[1]);
        obj->savedPitch = obj->pitch;
        obj->savedYaw = obj->yaw;
        obj->savedRoll = obj->roll;
    }
    return 2;
}
