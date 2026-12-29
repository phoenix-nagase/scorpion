#include "types.h"

typedef struct {
    u8 pad00[0x13C];
    int burst;
} VersusAircraft;

void startGunBurst(VersusAircraft *player) {
    player->burst = 4;
}
