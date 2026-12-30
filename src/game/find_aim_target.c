extern int *gFlightObjects[], gAimTargetIndex;
extern int *player __asm__("gFlightObjects"); /* FAKE(asm): address first slot independently */
extern int opponentDistance(int *, int *);
extern void getAimAngles(int *, int *, int *);

void findAimTarget(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int distance __asm__("$16");
    register int **slot __asm__("$17");
    register int i __asm__("$18");
    register int closest __asm__("$19") = 0xb500;
    register int **list __asm__("$20");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int *a __asm__("$4");
    register int *other __asm__("$5");
    register int *c __asm__("$6");
    int angles[2];

    gAimTargetIndex = -1;
    i = 1;
    list = gFlightObjects;
    do {
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        value = i << 2;
        slot = (int **)(value + (int)list);
        __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
        other = *slot;
        if (!other[12] || other[17] <= 0) continue;
        temp = other[0];
        if (temp != 1 || other[9] >= 32) continue;
        value = opponentDistance(*list, other);
        distance = value;
        if (value >= closest) continue;
        c = angles;
        __asm__("" : "=r"(c) : "0"(c)); /* FAKE(asm): preserve load and argument order */
        a = *slot;
        other = player;
        getAimAngles(a + 18, other + 18, c);
        value = angles[1];
        if (value < 0) value = -value;
        if (value <= 512) continue;
        c = angles;
        __asm__("" : "=r"(c) : "0"(c)); /* FAKE(asm): preserve load and argument order */
        a = player;
        other = *slot;
        getAimAngles(a + 18, other + 18, c);
        if (distance < 4608) {
            value = angles[1];
            if (value < 0) value = -value;
            value = value < 1024;
        } else {
            value = angles[1];
            if (value < 0) value = -value;
            value = value < 512;
        }
        if (value) {
            gAimTargetIndex = i;
            closest = distance;
        }
    } while (++i < 64);
}
