typedef struct VsMissile VsMissile;
struct VsMissile {
    int team, distance, index, parent, threat, pad14, target, hit;
    int pad20[2], frame, pad2C[6], health;
    int x, y, z, pad54, speed, pitch, yaw, roll, pad68;
    int dPitch, dYaw, dRoll, pad78, dx, dy, dz, pad88;
    int savedPitch, savedYaw, savedRoll, pad98, fromX, fromY, fromZ;
    int padA8[25], state, pad110[2], nearest, turnRate, misses;
    int pad124[7], timer;
};

extern VsMissile *gFlightObjects[];
void computeVelocity(int *);
void queuePositionedSound(int *, int);
void spawnFlash(int *);
void getAimAngles(int *, int *, int *);
int abs(int);
void updateFlightAngles(int *, int *);
int checkVsMissileHit(VsMissile *);
void spawnObjectTrail(VsMissile *);
int getTerrainHeight(int *);
void releaseLinkedObject(VsMissile *);

void updateVsMissile(VsMissile *arg) {
    int delta[4], angle[2];
    register VsMissile *p __asm__("$17") = arg; /* FAKE(asm): preserve register allocation */
    register int *pos __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register int cue __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int value __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int tmp __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int total __asm__("$4"); /* FAKE(asm): preserve register allocation */

    switch (p->state) {
    case 0:
        pos = &p->x;
        __asm__ volatile("" : "=r"(pos) : "0"(pos) : "memory", "$2"); /* FAKE(asm): reload object fields */
        p->frame = 257;
        p->savedPitch = p->pitch;
        p->savedYaw = p->yaw;
        p->savedRoll = p->roll;
        computeVelocity(pos);
        p->fromX = p->x;
        p->fromY = p->y;
        value = p->z;
        p->health = 0;
        p->fromZ = value;
        __asm__ volatile("" : : : "memory", "$4"); /* FAKE(asm): reload object fields */
        value = p->state;
        __asm__("" : "=r"(value) : "0"(value) : "$4"); /* FAKE(asm): preserve load and argument order */
        total = (int)pos;
        cue = 7;
        __asm__("" : "=r"(value) : "0"(value), "r"(cue), "r"(total)); /* FAKE(asm): preserve load and argument order */
        p->state = value + 1;
        p->timer = 5;
        p->team = 2;
        p->turnRate = 16384;
        queuePositionedSound((int *)total, cue);
        /* fall through */
    case 1:
        tmp = p->timer--;
        value = tmp / 2 * 2;
        if (tmp == value)
            spawnFlash(&p->x);
        p->x += p->dx;
        p->y += p->dy;
        p->z += p->dz;
        value = p->speed + 0x1654;
        tmp = 0x11C000;
        p->speed = value;
        if (value > tmp)
            p->speed = tmp;
        if (!p->timer) {
            p->timer = 0;
            p->state++;
            p->nearest = 0x7FFFFFF;
            p->misses = 20;
        }
        break;
    case 2:
        value = p->speed + 0x1654;
        tmp = 0x11C000;
        p->speed = value;
        if (value > tmp)
            p->speed = tmp;
        value = p->target;
        if (value >= 0) {
            value <<= 2;
            __asm__("" : "=r"(value) : "0"(value) : "$4", "memory"); /* FAKE(asm): reload object fields */
            p->dRoll = 0;
            p->dYaw = 0;
            p->dPitch = 0;
            p->roll = 0;
            {
                register VsMissile *target __asm__("$5") = *(VsMissile **)((char *)gFlightObjects + value); /* FAKE(asm): preserve register allocation */
                __asm__("" : "=r"(target) : "0"(target) : "$4", "$6"); /* FAKE(asm): preserve load and argument order */
                {
                    register int *dest __asm__("$6"); /* FAKE(asm): preserve register allocation */
                    total = (int)&p->x;
                    dest = angle;
                    __asm__("" : "=r"(target) : "0"(target), "r"(dest), "r"(total)); /* FAKE(asm): preserve load and argument order */
                    getAimAngles((int *)total, &target->x, dest);
                }
            }
            tmp = p->pitch;
            value = -0x5A000;
            tmp += value;
            value = (unsigned)tmp > 0xB3FFF;
            if (!value) {
                angle[1] = (angle[1] + 2048) & 4095;
                angle[0] = -angle[0];
            }
            tmp = angle[1];
            if ((unsigned)(tmp - 1025) < 1023)
                { value = ((tmp - 1024) ^ 2047) - 1024; angle[1] = value; }
            tmp = angle[1];
            if (tmp > 2048)
                { value = tmp - 4096; angle[1] = value; }
            tmp = angle[0];
            value = angle[1];
            total = abs(tmp) + abs(value);
            value = p->turnRate;
            tmp *= value;
            __asm__("nop\n\tnop" : "=r"(tmp) : "0"(tmp)); /* FAKE(asm): retain padding after mflo */
            tmp /= total;
            p->dPitch = tmp;
            value = angle[1];
            tmp = p->turnRate;
            value *= tmp;
            __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
            value /= total;
            p->dYaw = value;
            updateFlightAngles(&p->pitch, &p->dPitch);
            p->savedPitch = p->pitch;
            p->savedYaw = p->yaw;
            p->savedRoll = p->roll;
        }
        __asm__ volatile("" : : : "memory", "$4"); /* FAKE(asm): reload object fields */
        computeVelocity(&p->x);
        p->x += p->dx;
        p->y += p->dy;
        p->z += p->dz;
        tmp = gFlightObjects[p->parent]->x;
        value = p->x;
        tmp -= value;
        if (tmp < 0)
            tmp += 4095;
        delta[0] = tmp >> 12;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        tmp = gFlightObjects[p->parent]->y;
        value = p->y;
        tmp -= value;
        if (tmp < 0)
            tmp += 4095;
        delta[1] = tmp >> 12;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        tmp = gFlightObjects[p->parent]->z;
        value = p->z;
        tmp -= value;
        if (tmp < 0)
            tmp += 4095;
        value = delta[0];
        total = value * value;
        __asm__("nop" : "=r"(total) : "0"(total) : "$2"); /* FAKE(asm): retain padding after mflo */
        value = delta[1];
        value *= value;
        __asm__("nop" : "=r"(value), "=r"(tmp) : "0"(value), "1"(tmp) : "memory"); /* FAKE(asm): retain padding after mflo */
        tmp >>= 12;
        total += value;
        value = tmp * tmp;
        __asm__("nop" : "=r"(value), "=r"(tmp) : "0"(value), "1"(tmp) : "memory"); /* FAKE(asm): retain padding after mflo */
        __asm__("nop" : "=r"(value), "=r"(tmp) : "0"(value), "1"(tmp) : "memory"); /* FAKE(asm): retain padding after mflo */
        total += value;
        delta[2] = tmp;
        if (total > 0x6400000)
            goto expire; /* FAKE(goto): retain shared dispatch tails. */
        if (checkVsMissileHit(p) >= 0) {
            spawnObjectTrail(p);
            goto expire; /* FAKE(goto): retain shared dispatch tails. */
        }
        __asm__("" : "=r"(p) : "0"(p)); /* FAKE(asm): preserve load and argument order */
        value = getTerrainHeight(&p->x);
        tmp = p->y;
        tmp = tmp < (value << 12);
        if (!tmp) {
            p->x -= p->dx * 5;
            p->y -= p->dy * 5;
            p->z -= p->dz * 5;
            spawnObjectTrail(p);
            __asm__("" : "=r"(p) : "0"(p)); /* FAKE(asm): preserve load and argument order */
            queuePositionedSound(&p->x, 26);
expire:
            p->state = 3;
        } else {
            tmp = p->timer--;
            value = tmp / 2 * 2;
            if (tmp == value)
                spawnFlash(&p->x);
            if (p->target < 0)
                goto save; /* FAKE(goto): retain shared dispatch tails. */
            gFlightObjects[p->target]->threat = p->index;
        }
        if (p->target >= 0) {
            tmp = gFlightObjects[p->target]->x;
            value = p->x;
            tmp -= value;
            if (tmp < 0)
                tmp += 4095;
            delta[0] = tmp >> 12;
            __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
            tmp = gFlightObjects[p->target]->y;
            value = p->y;
            tmp -= value;
            if (tmp < 0)
                tmp += 4095;
            delta[1] = tmp >> 12;
            __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
            tmp = gFlightObjects[p->target]->z;
            value = p->z;
            tmp -= value;
            if (tmp < 0)
                tmp += 4095;
            value = delta[0];
            total = value * value;
            __asm__("nop" : "=r"(total) : "0"(total) : "$2"); /* FAKE(asm): retain padding after mflo */
            value = delta[1];
            value *= value;
            __asm__("nop" : "=r"(value), "=r"(tmp) : "0"(value), "1"(tmp) : "memory"); /* FAKE(asm): retain padding after mflo */
            tmp >>= 12;
            total += value;
            value = tmp * tmp;
            __asm__("nop" : "=r"(value), "=r"(tmp) : "0"(value), "1"(tmp) : "memory"); /* FAKE(asm): retain padding after mflo */
            delta[2] = tmp;
            __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
            total += value;
            if (p->nearest < total && !--p->misses)
                p->state = 3;
            p->nearest = total;
        }
save:
        p->fromX = p->x;
        p->fromY = p->y;
        p->fromZ = p->z;
        break;
    case 3:
        if (p->target >= 0)
            gFlightObjects[p->target]->hit = 0;
        releaseLinkedObject(p);
    }
}
