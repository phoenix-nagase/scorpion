#include "types.h"

extern int gVelocityMatrix[], gDropMatrix[];
extern void buildObjectRotation(s16 *, int *), gsLoadRotation(int *), SetTransMatrix(int *);
extern void RotTrans(s16 *, int *, int *);
extern int gObjects[], gObjectTransforms[], gAttachmentSlots[], gAttachmentDelays[], gDifficulty, gTrailFrame;
extern int gAttachmentOffsets[], findFreeObject(void);
extern void createVerticalGlow(int, int, int);

#define FIELD(base, idx, off) (*(int *)((int)(base) + (idx) + (off)))
#define OBJECT_STRIDE(n) do { \
    value = ((n) << 1) + (n); \
    value = (value << 2) + (n); \
    value = (value << 3) - (n); \
} while (0)
#define COPY_FIELD(off) do { \
    temp = *(int *)b; \
    OBJECT_STRIDE(temp); \
    temp = FIELD(p, 0, off); \
    value <<= 2; \
    FIELD(gObjects, value, off) = temp; \
} while (0)
#define COPY_POSITION(i) do { \
    OBJECT_STRIDE(temp); \
    temp = pos[i]; \
    a = FIELD(p, 0, 72 + 4*(i)); \
    value <<= 2; \
    temp <<= 12; \
    FIELD(gObjectTransforms, value, 4*(i)) = temp + a; \
} while (0)

void updateAttachments(int source) {
    /* FAKE(asm): preserve the original register allocation */
    register int *slot __asm__("$16");
    register int i __asm__("$17");
    register int p __asm__("$18") = source;
    register int *list __asm__("$19");
    register int one __asm__("$20");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");
    register int x __asm__("$7");
    int pos[4];
    s16 offset[4];
    int flags[2];

    value = FIELD(p, 0, 92);
    temp = 360;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    offset[0] = value / temp;
    offset[1] = FIELD(p, 0, 96) / temp;
    value = FIELD(p, 0, 100) / temp;
    b = (int)gVelocityMatrix;
    a = (int)offset;
    __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
    offset[2] = value;
    buildObjectRotation((s16 *)a, (int *)b);
    i = 0;
    list = gAttachmentSlots;
    one = 1;
    do {
        gsLoadRotation(gVelocityMatrix);
        SetTransMatrix(gDropMatrix);
        value = (i << 1) + i;
        value <<= 2;
        temp = *(u16 *)((int)gAttachmentOffsets + value);
        offset[0] = temp;
        temp = *(u16 *)((int)gAttachmentOffsets + value + 4);
        a = (int)offset;
        offset[1] = temp;
        value = *(u16 *)((int)gAttachmentOffsets + value + 8);
        b = (int)pos;
        c = (int)flags;
        __asm__("" : : "r"(a), "r"(b), "r"(c)); /* FAKE(asm): preserve load and argument order */
        offset[2] = value;
        RotTrans((s16 *)a, (int *)b, (int *)c);
        value = i << 2;
        value += (int)list;
        temp = *(int *)value;
        if (temp >= 0) {
            if (i < 10) {
                if (i < 4) {
                    OBJECT_STRIDE(temp);
                    temp = value << 2;
                    if (FIELD(gObjects, temp, 68) <= 0) goto detach; /* FAKE(goto): preserve the shared control path */
                    value = FIELD(gObjects, temp, 0);
                } else {
                    value = i << 2;
                    value += (int)list;
                    temp = *(int *)value;
                    OBJECT_STRIDE(temp);
                    a = value << 2;
                    temp = FIELD(gObjects, a, 48);
                    if (temp != 22) goto detach; /* FAKE(goto): preserve the shared control path */
                    value = FIELD(gObjects, a, 0);
                }
                if (value != one) {
detach:
                    value = i << 2;
                    value += (int)list;
                    temp = -1;
                    *(int *)value = temp;
                }
            }
            value = i << 2;
            b = value + (int)list;
            __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
            temp = *(int *)b;
            if (temp >= 0) {
                COPY_POSITION(0);
                temp = *(int *)b;
                COPY_POSITION(1);
                temp = *(int *)b;
                COPY_POSITION(2);
                COPY_FIELD(124);
                COPY_FIELD(128);
                COPY_FIELD(132);
                COPY_FIELD(92);
                COPY_FIELD(96);
                COPY_FIELD(100);
                continue;
            }
        }
        if (i < 4) {
            temp = 10;
            value = gTrailFrame;
            __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
            temp = value % temp;
            if (temp) continue;
            temp = -524288;
            a = pos[0];
            x = FIELD(p, 0, 72);
            b = pos[1];
            value = FIELD(p, 0, 76);
            c = pos[2];
            a <<= 12;
            b <<= 12;
            b += value;
            c <<= 12;
            value = FIELD(p, 0, 80);
            a += x;
            b += temp;
            createVerticalGlow(a, b, c + value);
            continue;
        }
        if (i < 10) {
            value = i << 2;
            slot = (int *)(value + (int)list);
            temp = *slot;
            value = gDifficulty;
            temp -= 1;
            *slot = temp;
            value <<= 2;
            value = FIELD(gAttachmentDelays, value, 0);
            temp = temp < value;
            if (temp) {
                a = findFreeObject();
                *slot = a;
                OBJECT_STRIDE(a);
                temp = value << 2;
                FIELD(gObjects, temp, 48) = 22;
                FIELD(gObjects, temp, 52) = one;
                FIELD(gObjects, temp, 68) = 60;
                FIELD(gObjects, temp, 12) = FIELD(p, 0, 8);
                FIELD(gObjects, temp, 24) = i - 4;
                value = (int)gObjects;
                value = temp + value;
                FIELD(value, 0, 64) = 0;
                FIELD(value, 0, 40) = 0;
                FIELD(gObjects, temp, 276) = 0;
                FIELD(gObjects, temp, 36) = 47;
                FIELD(gObjects, temp, 0) = one;
                if (i < 6) {
                    FIELD(gObjects, temp, 268) = one;
                } else {
                    OBJECT_STRIDE(a);
                    value <<= 2;
                    temp = 2;
                    FIELD(gObjects, value, 268) = temp;
                }
            }
        }
    } while (++i < 15);
}
