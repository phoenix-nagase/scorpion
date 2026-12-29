#include "types.h"

typedef struct Escort Escort;
typedef int (*EscortAction)(Escort *);
struct Escort {
    int pad00[9], model, pad28[2], active, status, pad38[3], health;
    int x, y, z, pad54[2], pitch, yaw, roll, pad68[9];
    int savedPitch, savedYaw, savedRoll, pad98[29];
    int stateA, stateB, stateC, stateD, stateE, pad120[8];
    int mode, target, pad148[7], a, b, c;
    EscortAction maneuver, current, last;
};

extern Escort *gFlightObjects[];
int updateTracking(Escort *, Escort *);
void prepareTracking(Escort *, Escort *);
int horizontalDistance(int *, int *);
int levelPilot(Escort *);
int findOpponent(Escort *, int *);
int trackOpponent(Escort *);
int doMissionActionFive(Escort *);
int rejoinEscort(Escort *);

int doMissionActionFive(Escort *obj) {
    int target[2], result;
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    obj->mode = 4;
    __asm__ volatile("" : : : "$5", "memory"); /* FAKE(asm): reload object fields */
    findOpponent(obj, target);
    if (target[0] >= 0) {
        prepareTracking(obj, gFlightObjects[target[0]]);
        result = updateTracking(obj, gFlightObjects[target[0]]);
    } else {
        result = levelPilot(obj);
    }
    if (gFlightObjects[obj->a]->active && gFlightObjects[obj->a]->health > 0) {
        if (target[0] < 0) {
            obj->target = obj->a;
            __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
            obj->mode = 4;
        }
        if ((result & 2) && horizontalDistance(&obj->x, &gFlightObjects[obj->a]->x) > 0x6000) {
            obj->current = rejoinEscort;
            obj->last = rejoinEscort;
        }
    } else if (result & 2) {
        obj->current = trackOpponent;
        obj->last = trackOpponent;
    }
    return result | 1;
}
