typedef struct {
    int pad00[2], index, pad0C[6], model, id, pad2C, active, pad34[2], visible;
    int pad40, health, x, y, z, pad54[2], pitch, yaw, roll, pad68;
    int dPitch, dYaw, dRoll, pad78, dx, dy, dz, pad88[29], fade;
    int pad100[3], phase, pad110[10], timer;
} FallingTarget;

extern int gInputDepths[][3], gTrailFrame;
void createVerticalGlow(int, int, int);
void createTrail(int *, int);
void resetAttackTimer(FallingTarget *);
void updateFlightAngles(int *, int *);
int biosRand(void);

void updateObject21(FallingTarget *obj) {
    int pos[4];
    register int value __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int tmp __asm__("$3"); /* FAKE(asm): preserve register allocation */

    switch (obj->phase) {
    case 0:
        obj->phase++;
        obj->visible = 1;
        obj->id = 6;
        obj->model = 55;
        obj->timer = 30;
        break;
    case 1:
        if (obj->health < 200) {
            tmp = 10;
            __asm__("" : "=r"(tmp) : "0"(tmp)); /* FAKE(asm): preserve load and argument order */
            tmp = gTrailFrame % tmp;
            if (!tmp) {
            register int x __asm__("$4"); /* FAKE(asm): preserve register allocation */
            register int z __asm__("$6"); /* FAKE(asm): preserve register allocation */
            register int delta __asm__("$5"); /* FAKE(asm): preserve register allocation */
            value = obj->y;
            x = obj->x;
            z = obj->z;
            __asm__("" : "=r"(z) : "0"(z), "r"(x), "r"(value) : "$5"); /* FAKE(asm): preserve load and argument order */
            delta = -0x80000;
            createVerticalGlow(x, value + delta, z);
            }
        }
        if (obj->health <= 0)
            obj->phase++;
        if (gInputDepths[obj->index][0] < 1024)
            obj->fade = 640;
        else
            obj->fade = 0;
        break;
    case 2:
        tmp = 10;
        __asm__("" : "=r"(tmp) : "0"(tmp)); /* FAKE(asm): preserve load and argument order */
        tmp = gTrailFrame % tmp;
        if (!tmp) {
            register int x __asm__("$4"); /* FAKE(asm): preserve register allocation */
            register int z __asm__("$6"); /* FAKE(asm): preserve register allocation */
            register int delta __asm__("$5"); /* FAKE(asm): preserve register allocation */
            value = obj->y;
            x = obj->x;
            z = obj->z;
            __asm__("" : "=r"(z) : "0"(z), "r"(x), "r"(value) : "$5"); /* FAKE(asm): preserve load and argument order */
            delta = -0x80000;
            createVerticalGlow(x, value + delta, z);
        }
        value = --obj->timer;
        if (value > 0 && (value & 1)) {
            tmp = biosRand();
            __asm__("" : "=r"(tmp) : "0"(tmp)); /* FAKE(asm): preserve load and argument order */
            value = tmp / 128;
            tmp = value;
            value = tmp % 256;
            tmp = obj->x;
            __asm__("" : "=r"(value) : "0"(value), "r"(tmp)); /* FAKE(asm): preserve load and argument order */
            value = ((value - 128) << 12) + tmp;
            pos[0] = value;
            tmp = biosRand();
            __asm__("" : "=r"(tmp) : "0"(tmp)); /* FAKE(asm): preserve load and argument order */
            value = tmp / 64;
            tmp = value;
            value = tmp % 512;
            tmp = obj->y;
            __asm__("" : "=r"(value) : "0"(value), "r"(tmp)); /* FAKE(asm): preserve load and argument order */
            value = ((value - 256) << 12) + tmp;
            pos[1] = value;
            tmp = biosRand();
            __asm__("" : "=r"(tmp) : "0"(tmp)); /* FAKE(asm): preserve load and argument order */
            value = tmp / 64;
            tmp = value;
            value = tmp % 512;
            value = (value - 256) << 12;
            tmp = obj->z;
            __asm__("" : "=r"(value) : "0"(value), "r"(tmp) : "$4"); /* FAKE(asm): preserve load and argument order */
            value += tmp;
            pos[2] = value;
            createTrail(pos, 32768);
        }
        value = obj->dy + 128;
        tmp = 0x50000;
        obj->dy = value;
        if (tmp < value)
            obj->dy = tmp;
        if (obj->y > 0) {
            obj->active = 0;
            resetAttackTimer(obj);
        }
        obj->dRoll = 0;
        obj->dYaw = 0;
        __asm__ volatile("" : : : "memory", "$2"); /* FAKE(asm): reload object fields */
        obj->dPitch = 1256;
        __asm__ volatile("" : : : "memory", "$4", "$5"); /* FAKE(asm): reload object fields */
        updateFlightAngles(&obj->pitch, &obj->dPitch);
        obj->x += obj->dx;
        obj->y += obj->dy;
        obj->z += obj->dz;
    }
}
