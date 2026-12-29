#ifndef GAME_PILOT_H
#define GAME_PILOT_H

#include "types.h"

typedef struct {
    int pad00[2], index, pad0C[3], target, pad1C[2], model;
    int pad28[8], x, y, z, pad54[2], pitch, yaw, roll;
    int pad68, dPitch, dYaw, dRoll, pad78[5], savedPitch, savedYaw, savedRoll;
    int pad98[31], state, turn, pad11C[2], action, type, arg1, arg2;
    int timer, pitchTimer, targetY, mode, opponent, speed;
} Pilot;

extern Pilot *gFlightObjects[];

#endif
extern int abs(int);
