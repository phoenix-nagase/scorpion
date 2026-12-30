typedef short Half;
extern int gAxisSinCos[];

#define HOLD(x) __asm__ volatile("" : "=r"(x) : "0"(x))
#define LOOKUP(pair, index) __asm__ volatile("lui %0, %%hi(gAxisSinCos)\n\taddu %0, %0, %1\n\tlw %0, %%lo(gAxisSinCos)(%0)" : "=&r"(pair) : "r"(index) : "memory")
#define WAIT() __asm__ volatile("nop")
/* Both paths of this redundant sign test land after the delay slot. */
#define WRAP(angle) __asm__ volatile(".set\tnoreorder\n\tbgez %0, 1f\n\tandi %0, %0, 4095\n1:\n\t.set\treorder" : "=r"(angle) : "0"(angle))

void gsAxisPair(void) {
    /* FAKE(asm): t7 is the incoming angle and outgoing cosine, t8 the sine */
    register int angle __asm__("$15");
    register int sine __asm__("$24");
    register int pair __asm__("$25");
    __asm__ volatile("" : "=r"(angle));
    pair = angle & 4095;
    if (angle < 0) {
        angle = -angle; HOLD(angle);
        WRAP(angle);
        sine = angle << 2; HOLD(sine);
        LOOKUP(pair,sine); WAIT();
        sine = (short)pair; HOLD(sine);
        sine = -sine; HOLD(sine);
        angle = pair >> 16; HOLD(angle);
        return;
    }
    sine = pair << 2; HOLD(sine);
    LOOKUP(pair,sine); WAIT();
    sine = (short)pair; HOLD(sine);
    angle = pair >> 16; HOLD(angle);
}
