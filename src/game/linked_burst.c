#include "types.h"

typedef struct {
    int type, distance, index, parent, pad10[5];
    int model, frame, pad2C, active, visible, pad38, flags;
    int side, health, x, y, z, pad54[2], pitch, yaw, roll;
    int pad68[41], phase, pad110, state, pad118[8];
    int timer, pad13C, spin, pad144[22];
} ImpactEffect;

extern ImpactEffect gObjects[];
int biosRand(void);
void scatterDebris(ImpactEffect *);
void createTrail(int *, int);

void createLinkedBurst(ImpactEffect *obj, int spread) {
    int pos[4], value, range, half, divisor;
    range = obj->timer * 20 + spread;
    value = biosRand();
    divisor = 32768 / range;
    half = range / 2;
    pos[0] = obj->x + ((value / divisor % range - half) << 12);
    pos[1] = obj->y - ((biosRand() / divisor % range - half) << 12);
    pos[2] = obj->z + ((biosRand() / divisor % range - half) << 12);
    createTrail(pos, 0x4000);
    if (!(obj->timer & 3))
        scatterDebris(obj);
}
