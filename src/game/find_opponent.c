#include "types.h"

typedef struct {
    int type;
    u8 pad04[0x20];
    int model, frame, field2C, active;
    u8 pad34[0x10];
    int health;
} Opponent;
extern Opponent *gFlightObjects[];
extern int opponentDistance(Opponent *, Opponent *);

int findOpponent(Opponent *obj, int *index) {
    int i, team, distance;
    int closest, type;

    *index = -1;
    type = obj->type;
    closest = 0x100001;
    if (type == 0) {
        team = 1;
    } else if (obj->type == 1) {
        team = 0;
    } else {
        return closest;
    }
    for (i = 0; i < 64; i++) {
        Opponent *candidate = gFlightObjects[i];
        if (candidate->active && candidate->health > 0 && candidate->type == team && candidate->model < 32) {
            distance = opponentDistance(obj, candidate);
            if (distance < closest) {
                *index = i;
                closest = distance;
            }
        }
    }
    return closest;
}
