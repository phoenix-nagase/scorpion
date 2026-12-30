typedef struct {
    int pad00[3], target, pad10[4], cooldown, pad24[9], x, y, z;
    int pad54[2], pitch, yaw, roll, pad68, dPitch, dYaw, dRoll;
    int pad78[38], state, pad114[8], timer, pad138[5], reload;
    int pad150[2], altitude;
} OrbitPilot;

extern int gAimWarningLimit;
extern OrbitPilot *gFlightObjects[];
extern OrbitPilot *targets[] __asm__("gFlightObjects"); /* FAKE(asm): separate symbol references for scheduling */
int findClosestOpponent(OrbitPilot *, int *);
int lookupSinQ12(int);
int opponentDistance(OrbitPilot *, OrbitPilot *);
int isWithinAimCone(OrbitPilot *, OrbitPilot *);
void launchEnemyMissile(OrbitPilot *);
int abs(int);
void getAimAngles(int *, int *, int *);
void updateFlightAngles(int *, int *);

int aimOrbitPilot(OrbitPilot *, OrbitPilot *);

int doMissionActionEight(OrbitPilot *p) {
    int indices[7];
     /* FAKE(pad): retain frame size */
    register int value __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register OrbitPilot **objects __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register OrbitPilot *opponent __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int wave __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int flags __asm__("$6"); /* FAKE(asm): preserve register allocation */

    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    findClosestOpponent(p, indices + 4);
    if (indices[4] < 0)
        return 0;
    switch (p->state) {
    case 0:
        p->altitude = p->y;
        p->timer = 0;
        p->reload = 0;
        p->state++;
        /* fall through */
    case 1:
        value = lookupSinQ12(p->timer);
        wave = value * 10;
        wave *= gAimWarningLimit;
        __asm__("nop\n\tnop" : "=r"(wave) : "0"(wave)); /* FAKE(asm): retain padding after mflo */
        if (wave < 0)
            wave += 4095;
        value = (wave >> 12) + p->altitude;
        p->y = value;
        opponent = targets[indices[4]];
        __asm__ volatile("" : : "r"(opponent) : "$4", "memory"); /* FAKE(asm): reload object fields */
        objects = gFlightObjects;
        if ((unsigned)(opponentDistance(p, opponent) - 0x1201) < 0x1200 &&
            isWithinAimCone(p, objects[indices[4]])) {
            p->target = indices[4];
            if (!p->reload) {
                if (p->cooldown <= 0) {
                    launchEnemyMissile(p);
                    p->target = -1;
                    p->reload = 120;
                }
            } else
                p->reload--;
        }
        p->timer += 40;
        if (p->timer >= 4096)
            p->timer = 0;
    }
    aimOrbitPilot(p, gFlightObjects[indices[4]]);
    flags = 4;
    __asm__("ori %0,%1,0" : "=r"(value) : "r"(flags)); /* FAKE(asm): move via ori, compiler emits addu */
    return value;
}
