#include "types.h"

typedef struct {
    int team, distance, index, parent, pad10[3], hit, pad20;
    int model, frame, pad2C, active, pad34[4], health;
    int x, y, z, pad54[18], fromX, fromY, fromZ;
    int padA8[26], startX, startY, startZ;
    int pad11C[11], weapon;
} HitCandidate;

typedef struct { int x, y, z, pad; } HitSample;

extern HitCandidate *gFlightObjects[];
extern s16 gVsHitTypes[];
extern s8 gVsHitDamage[];
void queuePositionedSound(int *, int);
void spawnObjectTrail(HitCandidate *);
int abs(int);

int checkVsProjectileHit(HitCandidate *arg) {
    register HitCandidate *obj __asm__("$9"); /* FAKE(asm): preserve register allocation */
    HitSample samples[6];
    int i, j;
    register HitCandidate *victim __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int square __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int count __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register HitSample *base __asm__("$7"); /* FAKE(asm): preserve register allocation */
    register HitSample *point __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int coord __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int x __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int y __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register int z __asm__("$4"); /* FAKE(asm): preserve register allocation */

    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    obj = arg;
    i = 0;
    base = samples;
    __asm__("" : "=r"(base) : "0"(base), "r"(i)); /* FAKE(asm): preserve load and argument order */
    count = 6;

    __asm__("" : "=r"(count) : "0"(count)); /* FAKE(asm): preserve load and argument order */
    for (; i < 6;) {
        coord = obj->x;
        square = (coord - obj->startX) / count * i;
        __asm__("nop" : "=r"(square) : "0"(square)); /* FAKE(asm): retain padding after mflo */
        __asm__ volatile("" : : : "$5", "memory"); /* FAKE(asm): reload object fields */
        point = base + i;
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
    for (i = 0; i < 65; i++) {
        if (gFlightObjects[i]->active && gVsHitTypes[gFlightObjects[i]->active] &&
            gFlightObjects[i]->team != obj->model && obj->parent != i) {
            for (j = 0; j < 6; j++) {
                square = j << 4;
                victim = gFlightObjects[i];
                __asm__("" : "=r"(square) : "0"(square), "r"(victim)); /* FAKE(asm): preserve load and argument order */
                square = ((HitSample *)((char *)samples + square))->x;
                coord = victim->x;
                x = coord - square;
                if (x < 0)
                    x += 4095;
                x >>= 12;
                square = j << 4;
                victim = gFlightObjects[i];
                __asm__("" : "=r"(square) : "0"(square), "r"(victim)); /* FAKE(asm): preserve load and argument order */
                square = ((HitSample *)((char *)samples + square))->y;
                coord = victim->y;
                y = coord - square;
                if (y < 0)
                    y += 4095;
                y >>= 12;
                square = j << 4;
                victim = gFlightObjects[i];
                __asm__("" : "=r"(square) : "0"(square), "r"(victim)); /* FAKE(asm): preserve load and argument order */
                square = ((HitSample *)((char *)samples + square))->z;
                coord = victim->z;
                z = coord - square;
                if (z < 0)
                    z += 4095;
                z >>= 12;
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
                square = x < 8192;
                if (square) {
                    victim = gFlightObjects[i];
                    square = 1;
                    victim->hit = square;
                    victim = gFlightObjects[i];
                    __asm__ volatile("" : "=r"(victim) : "0"(victim) : "$4"); /* FAKE(asm): preserve load and argument order */
                    square = victim->health;
                    __asm__ volatile("" : : : "$4"); /* FAKE(asm): preserve load and argument order */
                    victim->health = square - 10;
                    queuePositionedSound(&obj->x, 11);
                    return i;
                }
            }
        }
    }
    return -1;
}
