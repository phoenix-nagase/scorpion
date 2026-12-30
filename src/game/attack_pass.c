typedef struct PursuitPilot PursuitPilot;
typedef int (*PursuitAction)(PursuitPilot *, PursuitPilot *);
struct PursuitPilot {
    int pad00[2], index, parent, pad10, attacker, target;
    int pad1C[11], x, y, z, pad54[47], state, pad114[3], *table;
    PursuitAction action;
    int pad128[6], mode, opponent, pad148, reload, pad150[2], wait;
};

extern PursuitPilot *gFlightObjects[];
extern PursuitPilot *tracked[] __asm__("gFlightObjects"); /* FAKE(asm): preserve separate symbol references */
extern PursuitPilot *aimed[] __asm__("gFlightObjects"); /* FAKE(asm): preserve separate symbol references */
int updateTracking(PursuitPilot *, PursuitPilot *);
int pointPilotAtTarget(PursuitPilot *, PursuitPilot *);
int followPilot(PursuitPilot *, PursuitPilot *);
int prepareTracking(PursuitPilot *, PursuitPilot *);
int horizontalDistance(int *, int *);
int opponentDistance(PursuitPilot *, PursuitPilot *);
int isWithinAimCone(PursuitPilot *, PursuitPilot *);
int biosRand(void);
int abs(int);
void updateFlightSound(int);
void launchEnemyMissile(PursuitPilot *);
void launchProjectile(PursuitPilot *);

int runAttackPass(PursuitPilot *p) {
    int spare[6]; /* FAKE(pad): retain original stack frame */
    register PursuitPilot *enemy __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register PursuitPilot **objects __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register PursuitAction callback __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int value __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int factor __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int divisor __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int *row __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int *table __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int flags __asm__("$18"); /* FAKE(asm): preserve register allocation */
    static void *const states[] = {
        &&start, &&waiting, &&selectWeapon, &&missile, &&gun, &&finish, &&leave
    };

    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    divisor = p->y;
    __asm__("" : "=r"(divisor) : "0"(divisor)); /* FAKE(asm): preserve load and argument order */
    flags = 0;
    factor = 0x4E1FFFF;
    value = 0x464FFFE;
    factor = divisor + factor;
    value = (unsigned)value < (unsigned)factor;
    if (!value) {
        value = gFlightObjects[p->target]->y;
        factor = divisor - value;
        if (abs(factor) >= 0x4000) {
            if (factor > 0)
                value = divisor - 0x4000;
            else
                value = ((volatile PursuitPilot *)p)->y + 0x4000; /* FAKE(expr): force field reload. */
            p->y = value;
        }
    }
    prepareTracking(p, gFlightObjects[p->target]);
    factor = p->state;
    __asm__("" : "=r"(factor) : "0"(factor)); /* FAKE(asm): preserve load and argument order */
    value = 6;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    if ((unsigned)value < (unsigned)factor)
        goto reset; /* FAKE(goto): retain shared dispatch tails. */
    value = factor << 2;
    goto **(void **)((char *)states + value); /* FAKE(goto): retain shared dispatch tails. */
start:
        table = p->table;
        factor = table[4];
        if (factor < 0)
            factor += 3;
        factor >>= 2;
        factor <<= 2;
        row = (int *)(factor + (int)table);
        value = biosRand();
        __asm__("" : "=r"(row) : "0"(row)); /* FAKE(asm): preserve load and argument order */
        divisor = row[1];
        factor = 32768 / divisor;
        value /= factor;
        factor = value % divisor;
        p->wait = factor + row[0];
        value = biosRand();
        factor = 327;
        __asm__("" : "=r"(factor) : "0"(factor)); /* FAKE(asm): preserve load and argument order */
        value /= factor;
        factor = 100;
        __asm__("" : "=r"(factor) : "0"(factor)); /* FAKE(asm): preserve load and argument order */
        factor = value % factor;
        factor = factor < row[3];
        if (factor)
            p->action = updateTracking;
        else
            p->action = pointPilotAtTarget;
        p->state++;
waiting:
        if (p->wait) {
            p->wait--;
            goto track; /* FAKE(goto): retain shared dispatch tails. */
        }
        p->state++;
selectWeapon:
        if (opponentDistance(p, gFlightObjects[p->target]) <= 0x1200) {
            p->reload = 30;
            p->state = 4;
        } else {
            table = p->table;
            factor = table[4];
            if (factor < 0)
                factor += 3;
            factor >>= 2;
            factor <<= 2;
            row = (int *)(factor + (int)table);
            p->reload = row[2];
            if (!p->target)
                updateFlightSound(5);
            p->state = 3;
        }
        p->parent = p->target;
        goto track; /* FAKE(goto): retain shared dispatch tails. */
missile:
        if (p->reload) {
            p->reload--;
            goto track; /* FAKE(goto): retain shared dispatch tails. */
        }
        launchEnemyMissile(p);
        goto fired; /* FAKE(goto): retain shared dispatch tails. */
gun:
        if (!p->reload) {
fired:
            p->parent = -1;
            p->state = 5;
            goto track; /* FAKE(goto): retain shared dispatch tails. */
        }
        value = p->reload;
        factor = value;
        value = (value / 4) * 4;
        if (factor == value)
            launchProjectile(p);
        p->reload--;
        goto track; /* FAKE(goto): retain shared dispatch tails. */
finish:
        flags = 2;
        goto track; /* FAKE(goto): retain shared dispatch tails. */
leave:
        if (!p->wait)
            return 7;
        p->opponent = p->target;
        p->mode = 1;
        p->wait--;
        goto track; /* FAKE(goto): retain shared dispatch tails. */
reset:
        p->state = 0;
track:
    enemy = tracked[p->target];
    __asm__ volatile("" : : "r"(enemy) : "$4", "memory"); /* FAKE(asm): reload object fields */
    objects = gFlightObjects;
    if (isWithinAimCone(p, enemy))
        objects[p->target]->attacker = p->index;
    if (p->state >= 6)
        return 1;
    enemy = aimed[p->target];
    __asm__ volatile("" : : "r"(enemy) : "$4", "memory"); /* FAKE(asm): reload object fields */
    callback = p->action;
    __asm__("" : "=r"(callback) : "0"(callback) : "memory"); /* FAKE(asm): reload object fields */
    objects = gFlightObjects;
    if ((callback(p, enemy) & 2) && (flags & 2)) {
        if (opponentDistance(p, objects[p->target]) < 2304) {
            p->state = 6;
            p->wait = 120;
            return 5;
        }
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        return 7;
    }
    return 1;
}
