#include "types.h"

typedef struct {
    u32 attribute;
    s16 x, y;
    u16 w, h;
    u16 tpage;
    u8 u, v;
    s16 cx, cy;
    u8 r, g, b, pad;
    s16 mx, my;
    s16 scalex, scaley;
    s32 rotate;
} HudSprite;


typedef struct { s16 x, y, z, pad; } ShortVector;
typedef struct { s32 x, y, z, pad; } Vector;
typedef struct { s16 m[3][3]; s32 t[3]; } Matrix;
extern Matrix gDropMatrix, gVelocityMatrix;
extern void SetTransMatrix(Matrix *), gsLoadRotation(Matrix *), RotTrans(ShortVector *, Vector *, int *);
extern Matrix *buildObjectRotation(ShortVector *, Matrix *);
extern char gPlayerFlights[];

extern void gsTransposeMatrix(Matrix *, Matrix *);
extern int RotTransPers(ShortVector *, short *, int *, int *);
extern int gHudTargetCount[], gAimOffsetX, gAimOffsetY, gAimAlert, gTextTableIndex;
extern int gHudTargetVisible[], gReticlePos[];
extern HudSprite gHudTarget, gReticle;
extern short gHudTargetX;
extern void GsSortSprite(HudSprite *, void *, int);
extern void *gAimTable;
extern Vector gHudTargetLines[];
extern void initTargetLine(int, Vector *);

#define LINE (*(Vector *)((int)gHudTargetLines + temp))

void drawHudTarget(int slot) {
    Matrix m;
    ShortVector v;
    struct { short xy[2]; int depth, flag; } screen;
    /* FAKE(asm): preserve the original register allocation */
    register ShortVector *vec __asm__("$16");
    register int next __asm__("$17");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");
    register int e __asm__("$7");
    register int player __asm__("$18") = slot;

    __asm__("" : "=r"(player) : "0"(player)); /* FAKE(asm): preserve load and argument order */
    temp = gHudTargetCount[player];
    next = temp + 1;
    value = next;
    if (next < 0) value = temp + 16;
    value >>= 4;
    value <<= 4;
    next -= value;
    if (gAimAlert) {
        gHudTarget.cx = 32;
        gReticle.cx = 32;
    } else {
        gHudTarget.cx = 0;
        gReticle.cx = 0;
    }
    SetTransMatrix(&gDropMatrix);
    temp = player * 968;
    value = *(int *)(gPlayerFlights + temp + 0x5C);
    a = 360;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    v.x = value / a;
    v.y = *(int *)(gPlayerFlights + temp + 0x60) / a;
    value = *(int *)(gPlayerFlights + temp + 0x64) / a;
    vec = &v;
    b = (int)&m;
    a = (int)vec;
    __asm__("" : "=r"(a), "=r"(b) : "0"(a), "1"(b)); /* FAKE(asm): preserve load and argument order */
    v.z = value;
    buildObjectRotation((ShortVector *)a, (Matrix *)b);
    b = (int)&gVelocityMatrix;
    gsTransposeMatrix(&m, (Matrix *)b);
    gsLoadRotation(&gVelocityMatrix);
    temp = next << 4;
    value = player << 8;
    temp += value;
    v.x = LINE.x;
    value = (u16)LINE.y;
    a = (int)vec;
    b = (int)screen.xy;
    __asm__("" : "=r"(a), "=r"(b) : "0"(a), "1"(b)); /* FAKE(asm): preserve load and argument order */
    v.y = value;
    value = (u16)LINE.z;
    c = (int)&screen.depth;
    e = (int)&screen.flag;
    __asm__("" : "=r"(c), "=r"(e) : "0"(c), "1"(e)); /* FAKE(asm): preserve load and argument order */
    v.z = value;
    RotTransPers((ShortVector *)a, (short *)b, (int *)c, (int *)e);
    if (!gTextTableIndex) {
        value = (u16)screen.xy[1];
        temp = (u16)gAimOffsetY;
        value += temp;
        value -= 378;
    } else {
        value = (u16)screen.xy[1];
        temp = (u16)gAimOffsetY;
        value += temp;
        value -= 138;
    }
    gHudTarget.y = value;
    if (!player) {
        value = (u16)screen.xy[0];
        temp = (u16)gAimOffsetX;
        value += temp;
        value -= 90;
    } else {
        value = (u16)screen.xy[0];
        temp = (u16)gAimOffsetX;
        value += temp;
        value -= 232;
    }
    gHudTargetX = value;
    value = gHudTargetVisible[player];
    c = 1;
    if (value) {
        b = (int)gAimTable;
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        GsSortSprite(&gHudTarget, (void *)b, c);
        __asm__(""); /* FAKE(asm): preserve load and argument order */
    } else {
        b = (int)gReticlePos;
        __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
        value = *(u16 *)b;
        temp = (u16)gAimOffsetX;
        a = (int)&gReticle.x;
        __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
        *(s16 *)a = value + temp;
        value = *(u16 *)(b + 4);
        temp = (u16)gAimOffsetY;
        b = (int)gAimTable;
        *(s16 *)(a + 2) = value + temp;
        GsSortSprite((HudSprite *)(a - 4), (void *)b, c);
    }
    value = (int)gHudTargetCount;
    temp = player << 2;
    temp += value;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    a = *(int *)temp;
    value = a + 1;
    *(int *)temp = value;
    b = value;
    if (value < 0) value = a + 16;
    value >>= 4;
    value <<= 4;
    value = b - value;
    *(int *)temp = value;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    b = gHudTargetCount[player];
    temp = player << 8;
    value = (int)gHudTargetLines;
    a = player;
    b <<= 4;
    b += value;
    initTargetLine(a, (Vector *)(temp + b));
}
