#include "pilot.h"
int checkPilotAngle(Pilot *, Pilot *, int);
int checkTargetAngle(Pilot *, Pilot *, int);
int opponentDistance(Pilot *, Pilot *);

void prepareTracking(Pilot *obj, Pilot *target) {
    int distance;
    if (checkPilotAngle(obj, target, 0x200) && checkTargetAngle(target, obj, 0x600)) {
        distance = opponentDistance(obj, target);
        if (distance > 0xB500) {
            obj->opponent = target->index;
            obj->mode = 21;
        } else if (distance > 0x2800) {
            obj->opponent = target->index;
            obj->mode = 20;
        } else if (distance > 0x900) {
            obj->opponent = target->index;
            obj->mode = 17;
        } else {
            obj->opponent = target->index;
            obj->mode = 14;
        }
    }
}
