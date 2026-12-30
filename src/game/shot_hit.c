#include "types.h"

typedef struct {
    int team, distance, index, parent, pad10[3], hit, pad20;
    int model, frame, pad2C, active, pad34[3], owner, health;
    int x, y, z, pad54[18], fromX, fromY, fromZ;
    int padA8[26], startX, startY, startZ;
    int pad11C[9], weapon;
} CombatTarget;

typedef struct { int x, y, z, pad; } HitSample;

extern CombatTarget *gFlightObjects[];
extern int gHitRadiiSquared[], gTrailFrame;
int biosRand(void);
void updateViewSound(int);
void resetHudMarkers(CombatTarget *);
void createTimedEffect(int, int, int, int);
extern s8 gMissileDamage[];
void queuePositionedSound(int *, int);
void createObjectTrail(CombatTarget *);
int abs(int);

int checkProjectileHit(CombatTarget *arg) {
    register CombatTarget *obj __asm__("$19"); /* FAKE(asm): preserve register allocation */
    HitSample *samples = (HitSample *)0x1F800000;
    register CombatTarget **slot __asm__("$18"); /* FAKE(asm): preserve register allocation */
    register int i __asm__("$20"); /* FAKE(asm): preserve register allocation */
    register CombatTarget **objects __asm__("$8"); /* FAKE(asm): preserve register allocation */
    register CombatTarget *target __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register CombatTarget *last __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int finalZ __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register int j __asm__("$7"); /* FAKE(asm): preserve register allocation */
    register CombatTarget *victim __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int square __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int count __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register HitSample *base __asm__("$9"); /* FAKE(asm): preserve register allocation */
    register HitSample *point __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int coord __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register HitSample *sample __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register int offset __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int x __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register int y __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int z __asm__("$4"); /* FAKE(asm): preserve register allocation */

    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    obj = arg;
    base = samples;
    i = 0;
    __asm__("" : "=r"(base) : "0"(base), "r"(i)); /* FAKE(asm): preserve load and argument order */
    count = 6;

    __asm__("" : "=r"(count) : "0"(count)); /* FAKE(asm): preserve load and argument order */
    for (; i < 6;) {
        coord = obj->x;
        square = (coord - obj->startX) / count * i;
        __asm__("nop" : "=r"(square) : "0"(square)); /* FAKE(asm): retain padding after mflo */
        __asm__ volatile("" : : : "$5", "memory"); /* FAKE(asm): reload object fields */
        point = (HitSample *)((i << 4) + (int)base);
        __asm__("" : "=r"(point) : "0"(point)); /* FAKE(asm): preserve load and argument order */
        coord -= square;
        point->x = coord;
        coord = obj->y;
        square = (coord - obj->startY) / count * i;
        __asm__("nop\n\tnop" : "=r"(square) : "0"(square)); /* FAKE(asm): retain padding after mflo */
        coord -= square;
        point->y = coord;
        coord = obj->z;
        square = (coord - obj->startZ) / count * i;
        __asm__("nop" : "=r"(square) : "0"(square)); /* FAKE(asm): retain padding after mflo */
        i++;
        coord -= square;
        point->z = coord;
    }
    i = 0;
    objects = gFlightObjects;
    for (; i < 64; i++) {
        last = objects[i];
        __asm__("" : "=r"(i) : "0"(i)); /* FAKE(asm): preserve load and argument order */
        if (last->active && last->team != obj->model) {
            square = i << 2;
            j = 0;
            slot = (CombatTarget **)(square + (int)objects);
            for (; j < 6; j++) {
                offset = j << 4;
                victim = (*slot);
                __asm__("" : "=r"(offset) : "0"(offset), "r"(victim)); /* FAKE(asm): preserve load and argument order */
                sample = (HitSample *)(offset + (int)base);
                __asm__("" : "=r"(sample) : "0"(sample)); /* FAKE(asm): preserve load and argument order */
                coord = sample->x;
                square = victim->x;
                x = (square - coord) >> 12;
                square = victim->y;
                coord = sample->y;
                y = (square - coord) >> 12;
                square = victim->z;
                coord = sample->z;
                z = (square - coord) >> 12;
                if (abs(x) + abs(y) + abs(z) >= 0xB000)
                    break;
                x = x * x;
                __asm__("nop\n\tnop" : "=r"(x) : "0"(x)); /* FAKE(asm): retain padding after mflo */
                __asm__ volatile("" : : : "$2"); /* FAKE(asm): preserve load and argument order */
                square = y * y;
                __asm__("nop\n\tnop" : "=r"(square) : "0"(square)); /* FAKE(asm): retain padding after mflo */
                x += square;
                square = z * z;
                __asm__("nop\n\tnop" : "=r"(square) : "0"(square)); /* FAKE(asm): retain padding after mflo */
                x += square;
                square = x < gHitRadiiSquared[victim->model];
                if (square) {
                    victim->hit = 1;
                    (*slot)->health -= 10;
                    if ((unsigned)((*slot)->model - 36) < 3) {
                        (*slot)->fromX = sample->x;
                        (*slot)->fromY = sample->y;
                        (*slot)->fromZ = sample->z;
                    }
                    queuePositionedSound(&obj->x, 11);
                    if (!obj->parent && (*slot)->health + 10 > 0) {
                        if ((*slot)->model >= 32)
                            goto done; /* FAKE(goto): retain shared dispatch tails. */
                        if ((*slot)->health <= 0) {
                            coord = biosRand();
                            __asm__("" : "=r"(coord) : "0"(coord)); /* FAKE(asm): preserve load and argument order */
                            square = coord / 8192;
                            coord = square;
                            square = coord % 4;
                            updateViewSound(square + 17);
                        }
                    }
                    if ((*slot)->model < 32 && (gTrailFrame & 4)) {
                        square = biosRand();
                        target = *slot;
                        __asm__("" : "=r"(square) : "0"(square), "r"(target)); /* FAKE(asm): preserve load and argument order */
                        coord = square;
                        __asm__("" : "=r"(coord) : "0"(coord), "r"(target)); /* FAKE(asm): preserve load and argument order */
                        square = coord / 512;
                        coord = square;
                        square = coord % 64;
                        coord = target->x;
                        __asm__("" : "=r"(square) : "0"(square), "r"(coord)); /* FAKE(asm): preserve load and argument order */
                        x = ((square - 32) << 12) + coord;
                        square = biosRand();
                        target = *slot;
                        __asm__("" : "=r"(square) : "0"(square), "r"(target)); /* FAKE(asm): preserve load and argument order */
                        coord = square;
                        __asm__("" : "=r"(coord) : "0"(coord), "r"(target)); /* FAKE(asm): preserve load and argument order */
                        square = coord / 512;
                        coord = square;
                        square = coord % 64;
                        coord = target->y;
                        __asm__("" : "=r"(square) : "0"(square), "r"(coord)); /* FAKE(asm): preserve load and argument order */
                        y = ((square - 32) << 12) + coord;
                        square = biosRand();
                        last = *slot;
                        __asm__("" : "=r"(square) : "0"(square), "r"(last)); /* FAKE(asm): preserve load and argument order */
                        z = square;
                        __asm__("" : "=r"(z) : "0"(z), "r"(last)); /* FAKE(asm): preserve load and argument order */
                        square = z / 512;
                        z = square;
                        square = z % 64;
                        finalZ = square - 32;
                        finalZ <<= 12;
                        finalZ += last->z;
                        createTimedEffect(x, y, finalZ, 1280);
                    }
done:
                    return i;
                }
            }
        }
    }
    return -1;
}
