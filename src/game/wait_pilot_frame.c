extern int waitFrames(void *, int);

int waitOnePilotFrame(void *pilot) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    value = waitFrames(pilot, 1) != 0;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    value = -value & 2;
    return value | 5;
}
