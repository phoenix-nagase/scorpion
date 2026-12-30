typedef struct {
    int pad00[22], rise, pitch, yaw, roll, pad68, dPitch, dYaw, dRoll;
    int pad78[5], savedPitch, savedYaw, savedRoll, pad98;
    int turnPitch, turnYaw, turnRoll, padA8[25], phase, state;
    int pad114[8], timer, pad138[2], mode;
} Waver;

int biosRand(void);
int lookupSinQ12(int);
void updateFlightAngles(int *, int *);

int weavePilot(Waver *p) {
    register int value __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int tmp __asm__("$3"); /* FAKE(asm): preserve register allocation */

    p->mode = 0;
    switch (p->state) {
    case 0:
        tmp = biosRand();
        __asm__("" : "=r"(tmp) : "0"(tmp)); /* FAKE(asm): preserve load and argument order */
        if (tmp < 0)
            tmp += 16383;
        tmp >>= 14;
        value = (tmp / 2) * 2;
        if (tmp != value)
            value = 0x5A000;
        else
            value = -0x5A000;
        p->turnYaw = value;
        p->turnRoll = 0;
        p->turnPitch = 0;
        __asm__ volatile("" : : : "memory", "$4", "$5"); /* FAKE(asm): reload object fields */
        updateFlightAngles(&p->savedPitch, &p->turnPitch);
        p->rise = 0;
        p->dYaw = 0;
        p->dPitch = 0;
        p->timer = 0;
        p->state++;
        /* fall through */
    case 1:
        value = lookupSinQ12(p->timer);
        tmp = value * 15;
        p->rise = tmp;
        if (p->turnYaw >= 0) {
            value = lookupSinQ12(p->timer * 2);
            tmp = value / 2;
            p->dRoll = tmp;
        } else {
            value = lookupSinQ12(p->timer * 2);
            tmp = -2;
            __asm__("" : "=r"(tmp) : "0"(tmp)); /* FAKE(asm): preserve load and argument order */
            value /= tmp;
            p->dRoll = value;
        }
        if (p->timer >= 2048)
            p->dRoll = -p->dRoll;
        updateFlightAngles(&p->pitch, &p->dPitch);
        p->timer += 16;
        if (p->timer >= 4096)
            p->state++;
        break;
    case 2:
        value = p->turnYaw;
        p->turnRoll = 0;
        p->turnPitch = 0;
        if (value >= 0)
            value = -0x5A000;
        else
            value = 0x5A000;
        p->turnYaw = value;
        __asm__ volatile("" : : : "memory", "$4", "$5"); /* FAKE(asm): reload object fields */
        updateFlightAngles(&p->savedPitch, &p->turnPitch);
        p->turnYaw = 0;
        p->rise = 0;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        p->phase = 1;
        p->state = 0;
    }
    return 1;
}
