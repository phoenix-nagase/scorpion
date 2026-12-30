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

int checkMissileHit(CombatTarget *obj) {
    HitSample samples[4];
    register CombatTarget **objects __asm__("$21"); /* FAKE(asm): preserve register allocation */
    register CombatTarget **slot __asm__("$18"); /* FAKE(asm): preserve register allocation */
    register int i __asm__("$19"); /* FAKE(asm): preserve register allocation */
    register CombatTarget *last __asm__("$3"); /* FAKE(asm): preserve register allocation */
    int j;
    register CombatTarget *victim __asm__("$7"); /* FAKE(asm): preserve register allocation */
    register int square __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int count __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register HitSample *base __asm__("$7"); /* FAKE(asm): preserve register allocation */
    register HitSample *point __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int coord __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register HitSample *sample __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int x __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int y __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register int z __asm__("$4"); /* FAKE(asm): preserve register allocation */

    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    i = 0;
    base = samples;
    __asm__("" : "=r"(base) : "0"(base), "r"(i)); /* FAKE(asm): preserve load and argument order */
    count = 3;

    __asm__("" : "=r"(count) : "0"(count)); /* FAKE(asm): preserve load and argument order */
    for (; i < 3;) {
        coord = obj->x;
        square = (coord - obj->fromX) / count * i;
        __asm__("nop" : "=r"(square) : "0"(square)); /* FAKE(asm): retain padding after mflo */
        __asm__ volatile("" : : : "$5", "memory"); /* FAKE(asm): reload object fields */
        point = base + i;
        __asm__("" : "=r"(point) : "0"(point)); /* FAKE(asm): preserve load and argument order */
        coord -= square;
        point->x = coord;
        coord = obj->y;
        square = (coord - obj->fromY) / count * i;
        __asm__("nop\n\tnop" : "=r"(square) : "0"(square)); /* FAKE(asm): retain padding after mflo */
        coord -= square;
        point->y = coord;
        coord = obj->z;
        square = (coord - obj->fromZ) / count * i;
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
        if (last->active && last->team != obj->owner && i != obj->index) {
            square = i << 2;
            j = 0;
            slot = (CombatTarget **)(square + (int)objects);
            for (; j < 3; j++) {
                sample = (HitSample *)(j << 4);
                victim = (*slot);
                __asm__("" : "=r"(sample) : "0"(sample), "r"(victim)); /* FAKE(asm): preserve load and argument order */
                sample = (HitSample *)((int)samples + (int)sample);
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
                    continue;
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
                    victim->hit = 2;
                    if (((*slot)->health -= gMissileDamage[obj->weapon]) > 0)
                        createObjectTrail(obj);
                    if ((unsigned)((*slot)->model - 36) < 3) {
                        (*slot)->fromX = samples[j].x;
                        (*slot)->fromY = samples[j].y;
                        (*slot)->fromZ = samples[j].z;
                    }
                    queuePositionedSound(&obj->x, 5);
                    obj->x = samples[j].x;
                    obj->y = samples[j].y;
                    obj->z = samples[j].z;
                    if (!obj->parent) {
                        square = gMissileDamage[obj->weapon];
                        coord = (*slot)->health;
                        if (square + coord <= 0)
                            goto checkAlly; /* FAKE(goto): retain shared dispatch tails. */
                        resetHudMarkers(obj);
                        last = *slot;
                        if (last->model < 32 && last->health <= 0) {
                            coord = biosRand();
                            __asm__("" : "=r"(coord) : "0"(coord)); /* FAKE(asm): preserve load and argument order */
                            square = coord / 8192;
                            coord = square;
                            square = coord % 4;
                            updateViewSound(square + 17);
                            __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
                        } else {
                            coord = biosRand();
                            __asm__("" : "=r"(coord) : "0"(coord)); /* FAKE(asm): preserve load and argument order */
                            if (coord < 0) coord += 16383;
                            coord >>= 14;
                            square = coord % 2;
                            updateViewSound(square + 21);
                        }
                    }
checkAlly:
                    if (i == 1 && !objects[1]->team && objects[1]->model < 16) {
                        if (objects[1]->health < 90) {
                            if (objects[1]->health <= 0) {
                                updateViewSound(32);
                                __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
                                return i;
                            }
                            updateViewSound(34);
                            __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
                            return i;
                        } else
                            updateViewSound(33);
                    }
                    return i;
                }
            }
        }
    }
    return -1;
}
