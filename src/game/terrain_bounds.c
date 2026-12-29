#include "types.h"

typedef struct { int x, y, z; } Position;
typedef struct { int limit, z; } Boundary;
extern Boundary gOpenLeft[];
extern Boundary gOpenRight[];
extern Boundary gOpenBottom[];

int checkOpenBounds(Position *position) {
    /* FAKE(asm): hold the boundary indices through each fixed-point interpolation */
    register Position *pos __asm__("$10") = position;
    register int left __asm__("$4") = 0;
    register int z __asm__("$5");
    register int right __asm__("$8");
    register int bottom __asm__("$9");
    register int leftStep __asm__("$7");
    register int rightStep __asm__("$11");
    register int bottomStep __asm__("$12");
    register int i __asm__("$3");
    register int next __asm__("$6");
    register int tmp __asm__("$2");

    z = pos->z;
    __asm__("" : "=r"(z) : "0"(z)); /* FAKE(asm): load the depth before the last two indices */
    right = 0;
    bottom = 0;
    z /= 4096;
    if (z < 0) return 0;
    for (i = 0; i < 128; i++) {
        if (!left && z < gOpenLeft[i].z) left = i;
        if (!right && z < gOpenRight[i].z) right = i;
        if (!bottom && z < gOpenBottom[i].z) bottom = i;
    }
    tmp = (left - 1) << 3;
    leftStep = ((Boundary *)((char *)gOpenLeft + tmp))->z;
    __asm__("" : "=r"(left) : "0"(left)); /* FAKE(asm): recalculate the left boundary offset */
    tmp = gOpenRight[right - 1].z;
    __asm__(""); /* FAKE(asm): preserve load order */
    next = left << 3;
    left--;
    __asm__("" : "=r"(left) : "0"(left)); /* FAKE(asm): recalculate the left boundary offset */
    rightStep = z - tmp;
    tmp = gOpenBottom[bottom - 1].z;
    __asm__(""); /* FAKE(asm): preserve load order */
    left <<= 3;
    leftStep = z - leftStep;
    bottomStep = z - tmp;
    __asm__(""); /* FAKE(asm): preserve load order */
    z = ((Boundary *)((char *)gOpenLeft + left))->limit;
    tmp = ((Boundary *)((char *)gOpenLeft + next))->limit;
    left = ((Boundary *)((char *)gOpenLeft + left))->z;
    i = tmp - z;
    tmp = ((Boundary *)((char *)gOpenLeft + next))->z;
    i <<= 12;
    tmp -= left;
    i /= tmp;
    i *= leftStep;
    __asm__("nop"); /* FAKE(asm): retain the padding after mflo */
    tmp = pos->x;
    __asm__(""); /* FAKE(asm): preserve load order */
    z <<= 12;
    i += z;
    if (tmp < i) return -0x2003;

    next = right << 3;
    left = (right - 1) << 3;
    z = ((Boundary *)((char *)gOpenRight + left))->limit;
    tmp = ((Boundary *)((char *)gOpenRight + next))->limit;
    left = ((Boundary *)((char *)gOpenRight + left))->z;
    i = tmp - z;
    tmp = ((Boundary *)((char *)gOpenRight + next))->z;
    i <<= 12;
    tmp -= left;
    i /= tmp;
    i *= rightStep;
    __asm__("nop"); /* FAKE(asm): retain the padding after mflo */
    tmp = pos->x;
    __asm__(""); /* FAKE(asm): preserve load order */
    z <<= 12;
    i += z;
    tmp = i < tmp;
    if (tmp) return -0x2002;

    next = bottom << 3;
    left = (bottom - 1) << 3;
    z = ((Boundary *)((char *)gOpenBottom + left))->limit;
    tmp = ((Boundary *)((char *)gOpenBottom + next))->limit;
    left = ((Boundary *)((char *)gOpenBottom + left))->z;
    i = tmp - z;
    tmp = ((Boundary *)((char *)gOpenBottom + next))->z;
    i <<= 12;
    tmp -= left;
    i /= tmp;
    i *= bottomStep;
    __asm__("nop"); /* FAKE(asm): retain the padding after mflo */
    tmp = pos->y;
    __asm__(""); /* FAKE(asm): preserve load order */
    z <<= 12;
    i += z;
    {
        int result = (i < tmp) ? -0x2001 : 0;
        __asm__("" : : "r"(result)); /* FAKE(asm): retain the branchless lower bound */
        return result;
    }
}

extern Boundary gClosedLeft[];
extern Boundary gClosedRight[];
extern Boundary gClosedTop[];
extern Boundary gClosedBottom[];

int checkClosedBounds(Position *position) {
    /* FAKE(asm): hold the boundary indices through each fixed-point interpolation */
    register Position *pos __asm__("$11") = position;
    register int left __asm__("$4") = 0;
    register int right __asm__("$8") = 0;
    register int z __asm__("$5");
    register int top __asm__("$9");
    register int bottom __asm__("$10");
    register int leftStep __asm__("$7");
    register int rightStep __asm__("$12");
    register int topStep __asm__("$13");
    register int bottomStep __asm__("$14");
    register int i __asm__("$3");
    register int next __asm__("$6");
    register int tmp __asm__("$2");

    z = pos->z;
    __asm__("" : "=r"(z) : "0"(z)); /* FAKE(asm): load the depth before the last two indices */
    top = 0;
    bottom = 0;
    z /= 4096;
    if (z < 0) return 0;
    for (i = 0; i < 128; i++) {
        if (!left && z < gClosedLeft[i].z) left = i;
        if (!right && z < gClosedRight[i].z) right = i;
        if (!top && z < gClosedTop[i].z) top = i;
        if (!bottom && z < gClosedBottom[i].z) bottom = i;
    }
    tmp = (left - 1) << 3;
    leftStep = ((Boundary *)((char *)gClosedLeft + tmp))->z;
    __asm__("" : "=r"(left) : "0"(left)); /* FAKE(asm): recalculate the left boundary offset */
    tmp = gClosedRight[right - 1].z;
    __asm__(""); /* FAKE(asm): preserve load order */
    rightStep = z - tmp;
    tmp = gClosedTop[top - 1].z;
    __asm__(""); /* FAKE(asm): preserve load order */
    next = left << 3;
    left--;
    __asm__("" : "=r"(left) : "0"(left)); /* FAKE(asm): recalculate the left boundary offset */
    topStep = z - tmp;
    tmp = gClosedBottom[bottom - 1].z;
    __asm__(""); /* FAKE(asm): preserve load order */
    left <<= 3;
    leftStep = z - leftStep;
    bottomStep = z - tmp;
    __asm__(""); /* FAKE(asm): preserve load order */
    z = ((Boundary *)((char *)gClosedLeft + left))->limit;
    tmp = ((Boundary *)((char *)gClosedLeft + next))->limit;
    left = ((Boundary *)((char *)gClosedLeft + left))->z;
    i = tmp - z;
    tmp = ((Boundary *)((char *)gClosedLeft + next))->z;
    i <<= 12;
    tmp -= left;
    i /= tmp;
    i *= leftStep;
    __asm__("nop"); /* FAKE(asm): retain the padding after mflo */
    tmp = pos->x;
    __asm__(""); /* FAKE(asm): preserve load order */
    z <<= 12;
    i += z;
    if (tmp < i) return -0x2003;

    next = right << 3;
    left = (right - 1) << 3;
    z = ((Boundary *)((char *)gClosedRight + left))->limit;
    tmp = ((Boundary *)((char *)gClosedRight + next))->limit;
    left = ((Boundary *)((char *)gClosedRight + left))->z;
    i = tmp - z;
    tmp = ((Boundary *)((char *)gClosedRight + next))->z;
    i <<= 12;
    tmp -= left;
    i /= tmp;
    i *= rightStep;
    __asm__("nop"); /* FAKE(asm): retain the padding after mflo */
    tmp = pos->x;
    __asm__(""); /* FAKE(asm): preserve load order */
    z <<= 12;
    i += z;
    tmp = i < tmp;
    if (tmp) return -0x2002;

    next = top << 3;
    left = (top - 1) << 3;
    z = ((Boundary *)((char *)gClosedTop + left))->limit;
    tmp = ((Boundary *)((char *)gClosedTop + next))->limit;
    left = ((Boundary *)((char *)gClosedTop + left))->z;
    i = tmp - z;
    tmp = ((Boundary *)((char *)gClosedTop + next))->z;
    i <<= 12;
    tmp -= left;
    i /= tmp;
    i *= topStep;
    __asm__("nop"); /* FAKE(asm): retain the padding after mflo */
    tmp = pos->y;
    __asm__(""); /* FAKE(asm): preserve load order */
    z <<= 12;
    i += z;
    if (tmp < i) return -0x2000;

    next = bottom << 3;
    left = (bottom - 1) << 3;
    z = ((Boundary *)((char *)gClosedBottom + left))->limit;
    tmp = ((Boundary *)((char *)gClosedBottom + next))->limit;
    left = ((Boundary *)((char *)gClosedBottom + left))->z;
    i = tmp - z;
    tmp = ((Boundary *)((char *)gClosedBottom + next))->z;
    i <<= 12;
    tmp -= left;
    i /= tmp;
    i *= bottomStep;
    __asm__("nop"); /* FAKE(asm): retain the padding after mflo */
    tmp = pos->y;
    __asm__(""); /* FAKE(asm): preserve load order */
    z <<= 12;
    i += z;
    {
        int result = (i < tmp) ? -0x2001 : 0;
        __asm__("" : : "r"(result)); /* FAKE(asm): retain the branchless lower bound */
        return result;
    }
}
