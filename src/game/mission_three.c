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
int levelPilot(Escort *);
int trackOpponent(Escort *);
int doMissionActionThree(Escort *);

int doMissionActionThree(Escort *obj) {
    int result;

    if (gFlightObjects[obj->a]->active && gFlightObjects[obj->a]->health > 0 &&
        gFlightObjects[obj->a]->model < 32) {
        result = updateTracking(obj, gFlightObjects[obj->a]);
        prepareTracking(obj, gFlightObjects[obj->a]);
        return result | 1;
    }
    if (levelPilot(obj) & 2) {
        obj->current = trackOpponent;
        obj->last = trackOpponent;
        return 3;
    }
    return 1;
}
