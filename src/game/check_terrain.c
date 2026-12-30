#include "types.h"

typedef struct { s16 x, y, z, pad; } ShortVector;
typedef struct { s32 x, y, z, pad; } Vector;
typedef struct { s16 m[3][3]; s32 t[3]; } Matrix;
extern Matrix gDropMatrix, gVelocityMatrix;
extern void SetTransMatrix(Matrix *), gsLoadRotation(Matrix *);
extern Matrix *buildObjectRotation(ShortVector *, Matrix *);
extern void RotTrans(ShortVector *, Vector *, int *);
extern int getTerrainHeight(Vector *);

extern int gFlightRule;

int checkFlightTerrain(int *src, ShortVector *probes, int count, Vector *out) {
    ShortVector v;

    /* FAKE(asm): preserve the original register allocation */
    register Vector *dest __asm__("$16");
    register int i __asm__("$17");
    register int *obj __asm__("$18") = src;
    register int n __asm__("$19");
    register ShortVector *list __asm__("$20") = probes;
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");
    register ShortVector *p __asm__("$3");

    int result[4] = {0, 16, 241, 242};
    int height[1];

    __asm__("" : "=r"(obj) : "0"(obj)); /* FAKE(asm): preserve load and argument order */
    value = obj[5];
    temp = 360;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    v.x = value / temp;
    v.y = obj[6] / temp;
    value = obj[7] / temp;
    n = count;
    dest = out;
    b = (int)&gVelocityMatrix;
    a = (int)&v;
    __asm__("" : "=r"(a), "=r"(b) : "0"(a), "1"(b)); /* FAKE(asm): preserve load and argument order */
    v.z = value;
    buildObjectRotation((ShortVector *)a, (Matrix *)b);
    for (i = 0; i < n; i++) {
        gsLoadRotation(&gVelocityMatrix);
        SetTransMatrix(&gDropMatrix);
        temp = i << 3;
        p = (ShortVector *)(temp + (int)list);
        __asm__("" : "=r"(p) : "0"(p)); /* FAKE(asm): preserve load and argument order */
        v.x = p->x;
        value = (u16)p->y;
        a = (int)&v;
        __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
        v.y = value;
        value = (u16)p->z;
        b = (int)dest;
        c = (int)&height;
        __asm__("" : "=r"(b), "=r"(c) : "0"(b), "1"(c)); /* FAKE(asm): preserve load and argument order */
        v.z = value;
        RotTrans((ShortVector *)a, (Vector *)b, (int *)c);
        value = dest->x;
        temp = obj[0];
        dest->x = (value << 12) + temp;
        value = dest->y;
        temp = obj[1];
        dest->y = (value << 12) + temp;
        value = dest->z;
        temp = obj[2];
        dest->z = (value << 12) + temp;
        if (!gFlightRule) {
            value = getTerrainHeight(dest);
            a = (value - 64) << 12;
            height[0] = a;
            if (dest->y < a) continue;
            temp = a - 0x80000;
            height[0] = temp;
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            value = dest->y;
            if (value < temp) {
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                return i;
            }
            value = 0x100000;
            temp = height[0];
            temp += value;
            height[0] = temp;
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            value = dest->y;
            value = value < temp;
            if (value) {
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                return i + 16;
            }
            return i + 240;
        } else {
            a = getTerrainHeight(dest);
            height[0] = a;
            value = dest->y;
            temp = (a - 64) << 12;
            if (value < temp) continue;
            value = -a;
            __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
            value &= 3;
            return result[value];
        }
    }
    return -1;
}
