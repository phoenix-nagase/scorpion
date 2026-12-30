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
extern int gPlayerModels, gWingmanModels;
extern int gTerrainView[];

int linkPlayerModel(ModelObject *source, int player) {
    /* FAKE(asm): preserve the original register allocation */
    register ModelObject *obj __asm__("$17") = source;
    register int slot __asm__("$18");
    register int x __asm__("$5");
    register int y __asm__("$16");
    register int z __asm__("$6");
    register int sum __asm__("$4");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int *view __asm__("$4");
    register int level __asm__("$16");

    view = gTerrainView;
    __asm__("" : "=r"(view) : "0"(view)); /* FAKE(asm): preserve load and argument order */
    temp = obj->x;
    value = view[0];
    slot = player;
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
    if (x >= 0x4000) goto far; /* FAKE(goto): preserve the shared control path */
    if (x > 4096) level = 2;
    else {
        value = x < 1025;
        __asm__("" : "=r"(value) : "0"(value), "r"(y)); /* FAKE(asm): preserve load and argument order */
        level = value ^ 1;
    }
    __asm__("" : : "r"(x)); /* FAKE(asm): preserve load and argument order */
    value = level << 2;
    if (slot) temp = gWingmanModels;
    else temp = gPlayerModels;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    value = *(int *)(value + temp + 4);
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
