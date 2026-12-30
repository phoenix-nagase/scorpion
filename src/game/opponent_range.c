extern int *gFlightObjects[];
extern int opponentDistance(int *, int *), isWithinAimCone(int *, int *);

int hasOpponentInRange(int *object) {
    /* FAKE(asm): preserve the original register allocation */
    register int i __asm__("$16");
    register int **slot __asm__("$17");
    register int *p __asm__("$18") = object;
    register int team __asm__("$19");
    register int **list __asm__("$20");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int *other __asm__("$5");

    __asm__("" : "=r"(p) : "0"(p)); /* FAKE(asm): preserve load and argument order */
    if (!p[0]) team = 1;
    else {
        value = 1;
        __asm__("" : "=r"(value) : "0"(value) : "memory"); /* FAKE(asm): reload object fields */
        temp = p[0];
        if (temp != value) return 0;
        team = 0;
    }
    i = 0;
    list = gFlightObjects;
    do {
        value = i << 2;
        slot = (int **)(value + (int)list);
        other = *slot;
        value = other[12];
        i++;
        if (value && other[17] > 0 && other[0] == team && other[9] < 32 &&
            opponentDistance(p, other) <= 4608 && isWithinAimCone(p, *slot) == 1)
            return 1;
    } while (i < 64);
    return 0;
}
