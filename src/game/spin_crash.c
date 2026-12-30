typedef struct {
    int pad00[12], active, pad34[5], x, y, z, pad54[3], yaw;
    int pad64[7], spin, pad84[36], state, pad118[8], timer, pad13C, mode;
} CrashPilot;

void createTrail(int *, int);
void createTimedEffect(int, int, int, int);
void queuePositionedSound(int *, int);

int spinCrashPilot(CrashPilot *p) {
    int pos[4];
    register int *arg __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int timer __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int tick __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int flags __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int state __asm__("$3"); /* FAKE(asm): preserve register allocation */

    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    state = p->state;
    __asm__("" : "=r"(state) : "0"(state)); /* FAKE(asm): preserve load and argument order */
    flags = 0;
    p->mode = 0;
    switch (state) {
    case 0:
        p->timer = 90;
        p->state++;
        /* fall through */
    case 1:
        timer = p->timer;
        tick = 15;
        __asm__("" : "=r"(tick) : "0"(tick)); /* FAKE(asm): preserve load and argument order */
        tick = timer % tick;
        switch (tick) {
        case 0:
            arg = pos;
            pos[0] = p->x;
            pos[1] = p->y;
            __asm__ volatile("" : : "r"(arg) : "$5"); /* FAKE(asm): preserve load and argument order */
            pos[2] = p->z;
            createTrail(arg, 3072);
            createTimedEffect(p->x, p->y, p->z, 512);
            break;
        case 5:
            pos[0] = p->x - 40960;
            timer = p->y - 40960;
            goto small; /* FAKE(goto): retain shared dispatch tails. */
        case 10:
            pos[0] = p->x + 40960;
            timer = p->y;
small:
            pos[1] = timer;
            timer = p->z;
            __asm__ volatile("" : : : "$4"); /* FAKE(asm): preserve load and argument order */
            pos[2] = timer;
            createTrail(pos, 2048);
            createTimedEffect(pos[0], pos[1], pos[2], 512);
            break;
        }
        p->yaw += 32768;
        p->spin += 1536;
        flags |= 8;
        if (!p->timer || p->y >= 0)
            p->state++;
        p->timer--;
        break;
    case 2:
        p->active = 0;
        pos[0] = p->x;
        pos[1] = p->y;
        pos[2] = p->z;
        createTrail(pos, 12288);
        queuePositionedSound(&p->x, 5);
        return 0;
    }
    return flags | 1;
}
