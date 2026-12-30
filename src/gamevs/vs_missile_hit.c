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

int checkVsMissileHit(HitCandidate *obj) {
    HitSample samples[4];
    int i, j;
    register HitCandidate *victim __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int square __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int count __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register HitSample *base __asm__("$7"); /* FAKE(asm): preserve register allocation */
    register HitSample *point __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int coord __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int x __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register int y __asm__("$7"); /* FAKE(asm): preserve register allocation */
    register int z __asm__("$5"); /* FAKE(asm): preserve register allocation */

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
    for (i = 0; i < 65; i++) {
        if (gFlightObjects[i]->active && gVsHitTypes[gFlightObjects[i]->active] &&
            gFlightObjects[i]->team != obj->model && i != obj->index) {
            for (j = 0; j < 3; j++) {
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
                square = x < 2048;
                if (square) {
                    gFlightObjects[i]->hit = 2;
                    if ((gFlightObjects[i]->health -= gVsHitDamage[obj->weapon]) > 0)
                        spawnObjectTrail(obj);
                    queuePositionedSound(&obj->x, 5);
                    obj->x = samples[j].x;
                    obj->y = samples[j].y;
                    obj->z = samples[j].z;
                    return i;
                }
            }
        }
    }
    return -1;
}
