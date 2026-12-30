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
extern int gMissionModels;
extern int gTerrainView[];

int linkMissionModel(ModelObject *source) {
    /* FAKE(asm): preserve the original register allocation */
    register ModelObject *obj __asm__("$17") = source;
    register int x __asm__("$6");
    register int y __asm__("$16");
    register int z __asm__("$5");
    register int sum __asm__("$4");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int *view __asm__("$4");
    u8 classes[72] = {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 8, 8, 8, 8, 8, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 2,
        2, 2, 2, 3, 4, 3, 3, 3, 4, 4, 3, 2,
        2, 2, 2, 3, 3, 1, 1, 6, 5, 4, 4, 4,
        4, 2, 2, 2, 2, 2, 4, 3, 7, 7, 7, 2,
    };
    int limits[10][3] = {
        {16384, 2048, 1024},
        {32767, 12288, 6144},
        {16384, 2048, 512},
        {16384, 6144, 4096},
        {32767, 16384, 2048},
        {32767, 16384, 4096},
        {32767, 4096, 1024},
        {40, 4, 4},
        {16384, 4096, 1536},
        {16384, 10240, 6144},
    };
    register int level __asm__("$16"); /* FAKE(asm): reuse the vertical displacement register */
    register char *stack __asm__("$29"); /* FAKE(asm): read sp for the first table access */

    view = gTerrainView;
    __asm__("" : "=r"(view) : "0"(view)); /* FAKE(asm): preserve load and argument order */
    temp = obj->x;
    value = view[0];
    x = temp - value;
    temp = obj->y;
    value = view[1];
    y = temp - value;
    temp = obj->z;
    value = view[2];
    x >>= 13;
    y >>= 13;
    z = temp - value;
    z >>= 13;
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
    /* FAKE(stack): GCC copies classes to sp + 16. Avoid caching its address. */
    value = obj->model;
    temp = *(u8 *)(stack + value + 16);
    value = temp * 12;
    temp = (int)limits;
    temp += value;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    value = *(int *)temp;
    if (x >= value) goto far; /* FAKE(goto): preserve the shared control path */
    value = *(int *)(temp + 4);
    level = 2;
    if (value >= x) {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        __asm__("" : "=r"(x) : "0"(x)); /* FAKE(asm): preserve load and argument order */
        value = obj->model;
        temp = classes[value];
        value = temp * 12;
        value = *(int *)((int)limits + value + 8);
        level = value < x;
    }
    temp = obj->index;
    if (temp < 256) value = temp * 3 + level;
    else value = *(u8 *)&obj->index;
    value++;
    temp = gMissionModels;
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
