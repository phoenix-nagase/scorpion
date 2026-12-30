#ifndef GAME_BANKING_H
#define GAME_BANKING_H

#include "types.h"

typedef struct BankingPilot BankingPilot;
typedef int (*BankAction)(BankingPilot *, int);
struct BankingPilot {
    int pad00[9], model, pad28[8], x, y, z, pad54[2];
    int pitch, yaw, roll, pad68, dPitch, dYaw, dRoll, pad78[5];
    int savedPitch, savedYaw, savedRoll, pad98;
    int dp, dy, dr, padA8[27], state, turn, bank, pad120[6];
    int progress, target, pad140[22];
    BankAction step;
};

extern int gPilotRollRates[][9], gPilotPitchRates[][9], gPilotTurnRates[][9];
void updateFlightAngles(int *, int *);
int abs(int);

#endif
