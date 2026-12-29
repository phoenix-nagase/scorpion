#include "types.h"

typedef struct {
    u8 pad00[0x12C];
    int burst;
} Aircraft;

void startGunBurst(Aircraft *player) {
    player->burst = 4;
}
