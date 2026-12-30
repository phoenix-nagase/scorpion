typedef struct ActionPilot ActionPilot;
struct ActionPilot {
    int pad00, distance, pad08[66], state, pad114[3], *table;
    int (*action)(ActionPilot *, int, int);
    int type, arg1, arg2, timer, pad138[2], mode, pad144[5], wait;
};


int biosRand(void);
int choosePilotAction(ActionPilot *, int *);

int runPilotAction(ActionPilot *p) {
    int spare[2]; /* FAKE(pad): match local stack reservation */
    register int *table __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int *row __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int value __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int factor __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int divisor __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int flags __asm__("$18") = 0; /* FAKE(asm): preserve register allocation */
    register int offset __asm__("$2"); /* FAKE(asm): preserve register allocation */

    offset = p->table[0];
    if (offset < 0)
        offset += 3;
    table = p->table;
    __asm__("" : "=r"(offset) : "0"(offset), "r"(table)); /* FAKE(asm): preserve load and argument order */
    offset >>= 2;
    offset <<= 2;
    row = (int *)(offset + (int)table);
    switch (p->state) {
    case 0:
        value = biosRand();
        divisor = row[1];
        factor = 32768 / divisor;
        value /= factor;
        factor = value % divisor;
        p->wait = factor + row[0];
        p->state++;
        /* fall through */
    case 1:
        if (p->wait != 0) {
            p->wait--;
            break;
        }
        p->state++;
        /* fall through */
    case 2:
        choosePilotAction(p, row + 3);
        p->timer = row[2];
        p->state++;
        /* fall through */
    case 3:
        if (p->timer <= 0)
            p->mode = p->type;
        else
            p->mode = 1;
        p->timer--;
        if (!p->action(p, p->arg1, p->arg2))
            break;
        flags = 6;
        /* fall through */
    default:
        p->state = 0;
        break;
    }
    return flags | 1;
}
