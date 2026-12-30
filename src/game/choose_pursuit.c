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

int choosePursuit(PursuitPilot *p) {
    int spare[4]; /* FAKE(pad): retain original stack frame */
    register PursuitPilot *enemy __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register PursuitPilot **objects __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register PursuitAction callback __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int value __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int factor __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int divisor __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int *row __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int *table __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int flags __asm__("$19") = 0; /* FAKE(asm): preserve register allocation */
    register int height __asm__("$18"); /* FAKE(asm): preserve register allocation */

    if (p->target < 0) {
        p->state = 0;
        return 2;
    }
    switch (p->state) {
    case 0:
        table = p->table;
        factor = table[5];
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
        p->state++;
        /* fall through */
    case 1:
        if (p->wait) {
            p->wait--;
            break;
        }
        p->state++;
        /* fall through */
    case 2:
        table = p->table;
        factor = table[5];
        if (factor < 0)
            factor += 3;
        factor >>= 2;
        factor <<= 2;
        row = (int *)(factor + (int)table);
        value = (int)gFlightObjects[p->target];
        factor = p->y;
        value = ((PursuitPilot *)value)->y;
        factor -= value;
        if (factor < 0)
            factor += 4095;
        factor >>= 12;
        height = abs(factor);
        if (height > 256) {
            value = horizontalDistance(&p->x, &gFlightObjects[p->target]->x);
            factor = 5;
            __asm__("" : "=r"(factor) : "0"(factor)); /* FAKE(asm): preserve load and argument order */
            if (value / factor < height)
                goto follow; /* FAKE(goto): retain shared dispatch tails. */
        }
        value = biosRand();
        factor = 327;
        __asm__("" : "=r"(factor) : "0"(factor)); /* FAKE(asm): preserve load and argument order */
        value /= factor;
        factor = 100;
        __asm__("" : "=r"(factor) : "0"(factor)); /* FAKE(asm): preserve load and argument order */
        factor = value % factor;
        factor = factor < row[2];
        if (factor)
            p->action = updateTracking;
        else
            p->action = pointPilotAtTarget;
        goto selected; /* FAKE(goto): retain shared dispatch tails. */
follow:
        p->action = followPilot;
selected:
        p->state++;
        /* fall through */
    case 3:
        enemy = tracked[p->target];
        __asm__ volatile("" : : "r"(enemy) : "$4", "memory"); /* FAKE(asm): reload object fields */
        callback = p->action;
        if (!callback(p, enemy))
            break;
        flags = 6;
        /* fall through */
    default:
        p->state = 0;
    }
    prepareTracking(p, aimed[p->target]);
    factor = (int)p->action;
    __asm__("" : "=r"(factor) : "0"(factor) : "memory"); /* FAKE(asm): reload object fields */
    objects = gFlightObjects;
    if (factor != (int)followPilot) {
        divisor = p->y;
        factor = 0x4E1FFFF;
        value = 0x464FFFE;
        factor = divisor + factor;
        value = (unsigned)value < (unsigned)factor;
        if (!value) {
            value = objects[p->target]->y;
            factor = divisor - value;
            if (abs(factor) >= 0x4000) {
                if (factor > 0)
                    value = divisor - 0x4000;
                else
                    value = ((volatile PursuitPilot *)p)->y + 0x4000; /* FAKE(expr): force field reload. */
                p->y = value;
            }
        }
    }
    return flags | 1;
}
