#include "types.h"

typedef struct {
    int type, distance;
    u8 pad08[0x1C];
    int model, index, link, active;
    u8 pad34[0x14];
    int x, y, z;
    u8 pad54[0xA8];
    int draw;
} ModelObject;

extern int gsLengthRoot(int);
extern void GsLinkObject4(void *, void *, int);
extern int gPlayerModels;

int linkMissionModel(ModelObject *source, int *camera) {
    /* FAKE(asm): preserve the original register allocation */
    register ModelObject *obj __asm__("$17") = source;
    register int *cam __asm__("$8") = camera;
    register int x __asm__("$4");
    register int y __asm__("$16");
    register int z __asm__("$5");
    register int sum __asm__("$4");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    int limits[32][2] = {
        {4096, 2048},
        {4096, 2048},
        {4096, 2048},
        {4096, 2048},
        {4096, 2048},
        {4096, 2048},
        {4096, 2048},
        {4096, 2048},
        {4096, 2048},
        {4096, 2048},
        {4096, 2048},
        {4096, 2048},
        {4096, 2048},
        {4096, 2048},
        {4096, 2048},
        {4096, 2048},
        {4096, 2048},
        {20480, 12288},
        {4096, 2048},
        {0, 0},
        {0, 0},
        {0, 0},
        {0, 0},
        {0, 0},
        {0, 0},
        {0, 0},
        {0, 0},
        {0, 0},
        {0, 0},
        {0, 0},
        {0, 0},
        {0, 0},
    };
    register int level __asm__("$16"); /* FAKE(asm): reuse the vertical displacement register */
    register char *stack __asm__("$29"); /* FAKE(asm): read sp for the first table access */

    temp = obj->x;
    value = cam[0];
    x = temp - value;
    if (x < 0) x += 4095;
    temp = obj->y;
    value = cam[1];
    y = temp - value;
    x >>= 12;
    if (y < 0) y += 4095;
    temp = obj->z;
    value = cam[2];
    z = temp - value;
    y >>= 12;
    if (z < 0) z += 4095;
    z >>= 12;
    temp = __builtin_abs(x);
    value = __builtin_abs(y);
    temp += value;
    value = __builtin_abs(z);
    temp += value;
    value = 0xAFFF;
    if (temp > value) goto far; /* FAKE(goto): preserve the shared control path */
    sum = x * x;
    __asm__("nop\n\tnop" : "=r"(sum) : "0"(sum)); /* FAKE(asm): retain padding after mflo */
    value = y * y;
    __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
    sum += value;
    value = z * z;
    __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
    x = gsLengthRoot(sum + value);
    __asm__("" : "=r"(x) : "0"(x)); /* FAKE(asm): preserve load and argument order */
    value = 32767;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    if (value < x) goto far; /* FAKE(goto): preserve the shared control path */
    /* FAKE(stack): GCC copies limits to sp + 16. Avoid caching its address. */
    value = obj->active;
    value = *(int *)(stack + (value << 3) + 16);
    level = 2;
    if (value >= x) {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        __asm__("" : "=r"(x) : "0"(x)); /* FAKE(asm): preserve load and argument order */
        value = obj->active;
        value = limits[value][1];
        level = value < x;
    }
    temp = obj->index;
    if (temp < 256) value = temp * 3 + level;
    else value = *(u8 *)&obj->index;
    value++;
    temp = gPlayerModels;
    value = *(int *)((value << 2) + temp);
    sum = value + 12;
    value = obj->link;
    if (value != sum) {
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        obj->link = sum;
        GsLinkObject4((void *)sum, &obj->draw, 0);
    }
    return level;
far:
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    level = 3;
    __asm__("" : "=r"(level) : "0"(level)); /* FAKE(asm): preserve load and argument order */
    return level;
}
