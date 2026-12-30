#include "types.h"

typedef struct {
    int team, range, pad08, lock, pad10, trackedBy, pad18[3], model;
    int pad28[2], active, pad34, seen, pad3c[3], x, y, z;
    int pad54[47], timer, flags, pad118[172];
} TargetFlight;

typedef struct {
    int attr;
    s16 x, y;
    u16 w, h, page;
    u8 u, v;
    u16 clut, row;
    int color;
    s16 mx, my, sx, sy;
    int rotation;
} TargetIcon;

typedef struct { int id, slot; } TargetIndex;

extern int gHudTargetVisible[], gTargetHudState[], gHudFramePair[];
extern int gTargetHudCount, gTargetHudFrame, gTintCounter, gTextTableIndex;
extern TargetFlight *gFlightObjects[], gPlayerFlights[];
extern TargetIndex gObjectOrder[], gTargetHudIndex[];
extern TargetIcon gTargetHudIcons[], gTargetHudLabels[], gTargetHudCenter[];
extern int gVsPreviewPitch[], gVsPreviewYaw[], gVsPreviewRoll[];
extern int gPlayerFlightX[], gPlayerFlightY[], gPlayerFlightZ[];
extern int gAimTable, gVelocityMatrix[], gDropMatrix[], gTargetHudDigits[];
extern u16 gAimOffsetX, gAimOffsetY, gVsDirectionXY[];
extern void buildObjectRotation(s16 *, int *), buildViewRotation(s16 *, int *);
extern void gsTransposeMatrix(int *, int *), gsLoadRotation(int *), SetTransMatrix(int *);
extern int RotTransPers(s16 *, s16 *, int *, int *);
extern void RotTrans(s16 *, int *, int *);
extern int reserveObjectSlot(int, int), isWithinNarrowCone(TargetFlight *, TargetFlight *);
extern void drawHudNumber(int *, int, int, int, int);
extern void stopSoundCue(int), playSoundCueAlt(int, int, int);
extern void GsSortSprite(TargetIcon *, int, int), gsSortRotatedSprite(TargetIcon *, int, int);
extern int getRelativeAngle(int *, int *);

#define OBJECT gFlightObjects[gObjectOrder[i].id]
#define ICON gTargetHudIcons[gObjectOrder[i].slot]
#define LABEL gTargetHudLabels[gObjectOrder[i].slot]
#define CURRENT gTargetHudIcons[gTargetHudIndex[p].slot]
#define TARGET gFlightObjects[gTargetHudIndex[p].id]
#define CENTER gTargetHudCenter[p]

void drawTargetDisplay(int side) {
    register int offset __asm__("$16"); /* FAKE(asm): preserve register allocation */
    int i;
    TargetFlight **list;
    int p;
    int rival;
    int sound;
    int count;
    register int left __asm__("$23"); /* FAKE(asm): preserve register allocation */
    int right, timer;
    register int b __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int c __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register int v __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int u __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int a __asm__("$4"); /* FAKE(asm): preserve register allocation */
    int e;
    s16 vector[4], screen[4];
    int position[4], matrix[8];
    int depth, flag;

    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    p = side;
    count = 0;
    if (p == 0) {
        rival = 1;
        left = 127;
        right = 0;
        sound = 9;
    } else {
        rival = 0;
        left = 0;
        right = 127;
        sound = 10;
    }
    gHudTargetVisible[p] = 0;
    for (i = 0; i < 16; i++) {
        gTargetHudIcons[i].attr = 0x80000000;
        __asm__("" : "=r"(i) : "0"(i)); /* FAKE(asm): preserve load and argument order */
        gObjectOrder[i].id = -1;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    }
    gFlightObjects[rival]->trackedBy = -1;
    if (!gFlightObjects[rival]->active || !(gFlightObjects[rival]->flags & 1) ||
        gFlightObjects[rival]->range > 0x8000)
        goto hidden; /* FAKE(goto): retain shared dispatch tails. */
    u = gFlightObjects[rival]->model;
    if ((unsigned)(u - 5) < 2 || u == 7 || u == 19) {
        if (gFlightObjects[rival]->range >= 8192)
            goto hidden; /* FAKE(goto): retain shared dispatch tails. */
    }

    __asm__("" : "=r"(rival) : "0"(rival)); /* FAKE(asm): preserve load and argument order */
    v = (int)gFlightObjects;
    __asm__("" : "=r"(v) : "0"(v)); /* FAKE(asm): preserve load and argument order */
    list = (TargetFlight **)(rival * 4 + v);
    v = 1;
    offset = p * 15;
    offset *= 8;
    __asm__ volatile("" : "=r"(offset) : "0"(offset)); /* FAKE(asm): preserve load and argument order */
    u = (int)*list;
    __asm__ volatile("" : "=r"(u) : "0"(u)); /* FAKE(asm): preserve load and argument order */
    offset = (offset + p) * 2;
    ((TargetFlight *)u)->seen = v;
    v = gVsPreviewPitch[offset];
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    u = 360;
    __asm__("" : "=r"(u) : "0"(u)); /* FAKE(asm): preserve load and argument order */
    vector[0] = v / u;
    vector[1] = gVsPreviewYaw[offset] / u;
    vector[2] = gVsPreviewRoll[offset] / u;
    buildObjectRotation(vector, matrix);
    gsTransposeMatrix(matrix, gVelocityMatrix);
    gsLoadRotation(gVelocityMatrix);
    SetTransMatrix(gDropMatrix);
    u = (*list)->x - gPlayerFlightX[offset];
    u /= 4096;
    vector[0] = u;
    u = gFlightObjects[rival]->y - gPlayerFlightY[p * 242];
    u /= 4096;
    vector[1] = u;
    u = gFlightObjects[rival]->z - gPlayerFlightZ[p * 242];
    u /= 4096;
    vector[2] = u;
    if (RotTransPers(vector, screen, &depth, &flag) <= 0)
        goto hidden; /* FAKE(goto): retain shared dispatch tails. */
    if (gTextTableIndex)
        screen[1] -= 120;
    else
        screen[1] -= 360;
    if (p == 0)
        screen[0] -= 88;
    else
        screen[0] -= 230;
    if (__builtin_abs(screen[0]) >= 80 || __builtin_abs(screen[1]) >= 120)
        goto hidden; /* FAKE(goto): retain shared dispatch tails. */

    u = (int)gFlightObjects[rival];
    v = ((TargetFlight *)u)->flags;
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    ((TargetFlight *)u)->flags = v | 4;
    v = reserveObjectSlot(rival, count);
    gObjectOrder[v].id = rival;
    gObjectOrder[v].slot = count;
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    gTargetHudIcons[count].attr = 0x40000000;
    gTargetHudIcons[count].x = screen[0] - 8;
    gTargetHudIcons[count].y = screen[1] - 8;
    gTargetHudIcons[count].clut = 0;
    gTargetHudIcons[count].u = 176;
    if (gFlightObjects[rival]->range < 0x1200)
        gHudTargetVisible[p] = 1;
    b = (int)gFlightObjects[rival];
    v = ((TargetFlight *)b)->flags & 2;
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    count++;
    if (v && isWithinNarrowCone(gFlightObjects[p], (TargetFlight *)b)) {
        gFlightObjects[rival]->trackedBy = p;
        gFlightObjects[rival]->flags |= 8;
    }

hidden:
    if (!(gFlightObjects[rival]->flags & 4))
        gFlightObjects[rival]->flags &= ~0x10000;
    for (i = 0; i < 16; i++) {
        if (gObjectOrder[i].id >= 0 && (OBJECT->flags & 4)) {
            if (!(OBJECT->flags & 0x10000))
                OBJECT->timer = 8;
            timer = OBJECT->timer;
            if (timer) {
                ICON.sx = ICON.sy = (8 - timer) << 9;
                OBJECT->timer--;
            }
            OBJECT->flags |= 0x10000;
        }
    }
    if (gTargetHudIndex[p].id >= 0 && !(gFlightObjects[rival]->flags & 4)) {
        gTargetHudIndex[p].id = -1;
        gPlayerFlights[p].lock = -1;
        gTargetHudState[p] = 0;
    }
    if (gTargetHudIndex[p].id == -1 && count > 0)
        gTargetHudIndex[p].id = gObjectOrder[0].id;
    if (gTargetHudIndex[p].id >= 0) {
        for (i = 0; i < 16; i++) {
            if (gObjectOrder[i].id == gTargetHudIndex[p].id) {
                gTargetHudIndex[p].slot = gObjectOrder[i].slot;
                u = gFlightObjects[rival]->range;
                v = 10;
                __asm__("" : "=r"(v) : "0"(v)); /* FAKE(asm): preserve load and argument order */
                a = u / v;
                e = 0;
                if (a < 10)
                    e = 6;
                else if (a < 100)
                    e = 4;
                else if (a < 1000)
                    e = 2;
                drawHudNumber(gTargetHudDigits, 0, CURRENT.x + e, CURRENT.y + 14, a);
                break;
            }
        }
    }

    switch (gTargetHudState[p]) {
    case 0:
        stopSoundCue(sound);
        if (gTargetHudIndex[p].id >= 0 && (TARGET->flags & 8)) {
            CENTER.x = -8;
            CENTER.y = -8;
            gTargetHudCount = 227;
            gTargetHudFrame = 512;
            __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
            gTargetHudState[p] = 1;
        }
        break;
    case 1:
        if (gTargetHudIndex[p].id < 0 || !(TARGET->flags & 8)) {
            gTargetHudState[p] = 0;
            stopSoundCue(sound);
            break;
        }
        i = gTintCounter;
        u = i;
        if (i < 0)
            i += 3;
        i >>= 2;
        v = i << 2;
        i = u - v;
        if (i < 2)
            stopSoundCue(sound);
        else if (i == 2)
            playSoundCueAlt(sound, left, right);
        v = p * 9;
        __asm__ volatile("" : "=r"(v) : "0"(v)); /* FAKE(asm): preserve load and argument order */
        c = p * 8;
        a = gTargetHudIndex[p].slot;
        __asm__ volatile("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
        b = v * 4;
        u = *(s16 *)((u8 *)gTargetHudCenter + b + 4);
        __asm__ volatile("" : "=r"(u) : "0"(u)); /* FAKE(asm): preserve load and argument order */
        if (__builtin_abs(u - gTargetHudIcons[a].x) < 4 &&
            __builtin_abs(*(s16 *)((u8 *)gTargetHudCenter + b + 6) - gTargetHudIcons[a].y) < 4) {
            gHudFramePair[p] = 0;
            __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
            v = p * 120;
            __asm__ volatile("" : "=r"(v) : "0"(v)); /* FAKE(asm): preserve load and argument order */
            u = gTargetHudIndex[p].id;
            __asm__ volatile("" : "=r"(u) : "0"(u)); /* FAKE(asm): preserve load and argument order */
            v = (v + p) * 8;
            *(int *)((u8 *)gPlayerFlights + v + 12) = u;
            gTargetHudState[p] = 2;
            stopSoundCue(sound);
            playSoundCueAlt(sound, left, right);
            break;
        }
        CENTER.u = 224;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        a = (int)gTargetHudCenter;
        b = gAimTable;
        __asm__ volatile("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
        GsSortSprite((TargetIcon *)a + p, b, 1);
        if (CENTER.x >= CURRENT.x + 3)
            CENTER.x -= 3;
        else if (CENTER.x <= CURRENT.x - 3)
            CENTER.x += 3;
        if (CENTER.y >= CURRENT.y + 3)
            CENTER.y -= 3;
        else if (CENTER.y <= CURRENT.y - 3)
            CENTER.y += 3;
        break;
    case 2:
        if (gTargetHudIndex[p].id < 0 || TARGET->range >= 0x2800) {
            gPlayerFlights[p].lock = -1;
            gHudFramePair[p] = 0;
            gTargetHudState[p] = 0;
            break;
        }
        v = p * 120;
        __asm__ volatile("" : "=r"(v) : "0"(v)); /* FAKE(asm): preserve load and argument order */
        u = gTargetHudIndex[p].id;
        __asm__ volatile("" : "=r"(u) : "0"(u)); /* FAKE(asm): preserve load and argument order */
        v = (v + p) * 8;
        *(int *)((u8 *)gPlayerFlights + v + 12) = u;
        gHudFramePair[p]++;
        CURRENT.attr = 0x40000000;
        CURRENT.u = 192;
        CURRENT.v = 0;
        CURRENT.clut = 16;
        break;
    }
    for (i = 0; i < count; i++) {
        if (gObjectOrder[i].id < 0)
            continue;
        if (OBJECT->model >= 32) {
            LABEL.u = 144;
            LABEL.v = 56;
        } else if (OBJECT->model < 14) {
            LABEL.u = OBJECT->model * 16;
            LABEL.v = 48;
        } else {
            LABEL.u = (OBJECT->model - 14) * 16;
            LABEL.v = 56;
        }
        LABEL.x = ICON.x - 15;
        LABEL.y = ICON.y;
        if (OBJECT->timer) {
            ICON.x += 8;
            ICON.y += 8;
            gsSortRotatedSprite(&ICON, gAimTable, 1);
        } else {
            GsSortSprite(&ICON, gAimTable, 1);
            __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
            v = gObjectOrder[i].slot;
            __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
            c = 1;
            b = gAimTable;
            a = v * 36;
            v = (int)gTargetHudLabels;
            GsSortSprite((TargetIcon *)(a + v), b, c);
        }
    }
    i = -1;
    if (gPlayerFlights[p].lock >= 0) {
        if (!(gFlightObjects[gPlayerFlights[p].lock]->flags & 4))
            i = gPlayerFlights[p].lock;
    } else if (!(gFlightObjects[rival]->flags & 4) &&
               !isWithinNarrowCone(gFlightObjects[p], gFlightObjects[rival])) {
        i = rival;
    }
    if (i >= 0) {
        a = p * 968;
        b = (int)gFlightObjects[i];
        __asm__ volatile("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
        u = (int)gPlayerFlightX;
        i = getRelativeAngle((int *)(a + u), (int *)(b + 72));
        vector[0] = vector[1] = 0;
        vector[2] = i;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        buildViewRotation(vector, matrix);
        gsLoadRotation(matrix);
        SetTransMatrix(gDropMatrix);
        vector[0] = 66;
        vector[1] = vector[2] = 0;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        RotTrans(vector, position, &flag);
        v = *(u16 *)&position[0];
        u = gAimOffsetX;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        a = (int)gVsDirectionXY;
        __asm__ volatile("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
        *(u16 *)a = v + u;
        v = *(u16 *)&position[1];
        u = gAimOffsetY;
        b = gAimTable;
        __asm__ volatile("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
        c = 1;
        *(u16 *)(a + 2) = v + u;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        *(int *)(a + 28) = i * 360;
        gsSortRotatedSprite((TargetIcon *)(a - 4), b, c);
    }
}
