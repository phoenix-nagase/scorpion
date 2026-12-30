typedef struct ActionPilot ActionPilot;
struct ActionPilot {
    int pad00, distance, pad08[66], state, pad114[3], *table;
    int (*action)(ActionPilot *, int, int);
    int type, arg1, arg2, timer, pad138[2], mode, pad144[5], wait;
};

extern int gPilotActionIndex;
int biosRand(void);
int choosePilotAction(ActionPilot *, int *);

int runRangedAction(ActionPilot *p) {
    int spare[2]; /* FAKE(pad): match local stack reservation */
    register int *table __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int *row __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int value __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int factor __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int divisor __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int flags __asm__("$18") = 0; /* FAKE(asm): preserve register allocation */
    register int offset __asm__("$3"); /* FAKE(asm): preserve register allocation */

    switch (p->state) {
    case 0:
        if (p->distance > 0x2800)
            offset = p->table[3];
        else if (p->distance > 0x1200)
            offset = p->table[2];
        else
            offset = p->table[1];
        if (offset < 0)
            offset += 3;
        table = p->table;
        __asm__("" : "=r"(offset) : "0"(offset), "r"(table)); /* FAKE(asm): preserve load and argument order */
        offset >>= 2;
        offset <<= 2;
        row = (int *)(offset + (int)table);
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
        if (p->wait <= 0) {
            p->state++;
            break;
        }
        flags = 4;
        p->wait--;
        break;
    case 2:
        if (p->distance > 0x2800)
            offset = p->table[3];
        else if (p->distance > 0x1200)
            offset = p->table[2];
        else
            offset = p->table[1];
        if (offset < 0)
            offset += 3;
        table = p->table;
        __asm__("" : "=r"(offset) : "0"(offset), "r"(table)); /* FAKE(asm): preserve load and argument order */
        offset >>= 2;
        offset <<= 2;
        row = (int *)(offset + (int)table);
        choosePilotAction(p, row + 2);
        p->state++;
        /* fall through */
    case 3:
        p->mode = p->type;
        if (!p->action(p, p->arg1, p->arg2))
            break;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        p->state = 0;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        gPilotActionIndex = -1;
        flags = 6;
        break;
    default:
        p->state = 0;
        break;
    }
    return flags | 1;
}
