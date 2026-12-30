extern int gFlightObjects[], gWingmanObject;

void findWingman(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int i __asm__("$4") = 1;
    register int list __asm__("$5") = (int)gFlightObjects;
    register int value __asm__("$2");
    register int obj __asm__("$3");

    __asm__("" : "=r"(list) : "0"(list)); /* FAKE(asm): preserve load and argument order */
    do {
        value = i << 2;
        value += list;
        obj = *(int *)value;
        if (*(int *)(obj + 48) && *(int *)(obj + 36) < 15) {
            value = 0;
            __asm__("" : : "r"(value)); /* FAKE(asm): preserve load and argument order */
            gWingmanObject = obj;
            return;
        }
    } while (++i < 8);
}
