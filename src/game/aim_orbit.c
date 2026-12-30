typedef struct {
    int pad00[3], target, pad10[4], cooldown, pad24[9], x, y, z;
    int pad54[2], pitch, yaw, roll, pad68, dPitch, dYaw, dRoll;
    int pad78[38], state, pad114[8], timer, pad138[5], reload;
    int pad150[2], altitude;
} OrbitPilot;

extern int gAimWarningLimit;
extern OrbitPilot *gFlightObjects[];
int findClosestOpponent(OrbitPilot *, int *);
int lookupSinQ12(int);
int opponentDistance(OrbitPilot *, OrbitPilot *);
int isWithinAimCone(OrbitPilot *, OrbitPilot *);
void launchEnemyMissile(OrbitPilot *);
int abs(int);
void getAimAngles(int *, int *, int *);
void updateFlightAngles(int *, int *);

int aimOrbitPilot(OrbitPilot *p, OrbitPilot *target) {
    int angles[2];

    register int pitch __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int value __asm__("$2"); /* FAKE(asm): preserve register allocation */

    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    p->dRoll = 0;
    p->dYaw = 0;
    __asm__ volatile("" : : : "$4", "memory"); /* FAKE(asm): reload object fields */
    getAimAngles(&p->x, &target->x, angles);
    if (abs(angles[1]) < 11)
        p->yaw = angles[1] * 360 + p->yaw;
    else if (angles[1] >= 0)
        p->yaw += 2048;
    else
        p->yaw -= 2048;
    if (abs(angles[0]) < 11)
        p->dPitch = 0;
    else {
        value = angles[0];
        if (value < 0)
            value = -3072;
        else
            value = 3072;
        p->dPitch = value;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        if ((unsigned)(p->pitch - 0x14001) > 0x13FFFE)
            {
                __asm__ volatile("" : : : "$4", "$5"); /* FAKE(asm): preserve load and argument order */
                updateFlightAngles(&p->pitch, &p->dPitch);
            }
        else {
            value = 0xB0000;
            pitch = p->pitch;
            __asm__("" : "=r"(value) : "0"(value), "r"(pitch)); /* FAKE(asm): preserve load and argument order */
            value |= 0x3FFF;
            value = value < pitch;
            if (!value)
                value = 0x14000;
            else
                value = 0x154000;
            p->pitch = value;
        }
    }
    return 2;
}
