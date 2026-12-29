#include "model_primitive.h"

void biosTmdMemset(void *, int, int);
int GetGraphDebug(void);
int bootPrintf(const char *, ...);
extern char gTmdLitF3[];
extern char gTmdLitG3[];
extern char gTmdLitFT3[];
extern char gTmdLitGT3[];
extern char gTmdUnlitF3[];
extern char gTmdUnlitG3[];
extern char gTmdUnlitFT3[];
extern char gTmdUnlitGT3[];
extern char gTmdLitF4[];
extern char gTmdLitG4[];
extern char gTmdLitFT4[];
extern char gTmdLitGT4[];
extern char gTmdUnlitF4[];
extern char gTmdUnlitG4[];
extern char gTmdUnlitFT4[];
extern char gTmdUnlitGT4[];
extern char gTmdUnsupportedFormat[];

#define HALF(offset) (*(u16 *)(src + (offset)))
#define RGB(i, offset) \
    out->color[i].r = src[offset]; \
    out->color[i].g = src[(offset) + 1]; \
    out->color[i].b = src[(offset) + 2]
#define UV(i) \
    out->uv[i].u = src[4 + 4 * (i)]; \
    out->uv[i].v = src[5 + 4 * (i)]

int decodeTmdPrimitive(u8 *src, TmdPrimitive *out) {
    biosTmdMemset(out, 0, 4);
    out->code = *(u32 *)src;
    switch (out->code & 0xFDFFFFFF) {
    case 0x20000304:
        if (GetGraphDebug() == 2) bootPrintf(gTmdLitF3);
        RGB(0, 4);
        RGB(1, 4);
        RGB(2, 4);
        out->vertexIndex[0] = HALF(10);
        out->vertexIndex[1] = HALF(12);
        out->vertexIndex[2] = HALF(14);
        out->normalIndex[0] = HALF(8);
        out->normalIndex[1] = HALF(8);
        out->normalIndex[2] = HALF(8);
        return 16;
    case 0x30000406:
        if (GetGraphDebug() == 2) bootPrintf(gTmdLitG3);
        RGB(0, 4);
        RGB(1, 4);
        RGB(2, 4);
        out->vertexIndex[0] = HALF(10);
        out->vertexIndex[1] = HALF(14);
        out->vertexIndex[2] = HALF(18);
        out->normalIndex[0] = HALF(8);
        out->normalIndex[1] = HALF(12);
        out->normalIndex[2] = HALF(16);
        return 20;
    case 0x24000507:
        if (GetGraphDebug() == 2) bootPrintf(gTmdLitFT3);
        out->page = HALF(10);
        out->clut = HALF(6);
        UV(0);
        UV(1);
        UV(2);
        out->vertexIndex[0] = HALF(18);
        out->vertexIndex[1] = HALF(20);
        out->vertexIndex[2] = HALF(22);
        out->normalIndex[0] = HALF(16);
        out->normalIndex[1] = HALF(16);
        out->normalIndex[2] = HALF(16);
        return 24;
    case 0x34000609:
        if (GetGraphDebug() == 2) bootPrintf(gTmdLitGT3);
        out->page = HALF(10);
        out->clut = HALF(6);
        UV(0);
        UV(1);
        UV(2);
        out->vertexIndex[0] = HALF(18);
        out->vertexIndex[1] = HALF(22);
        out->vertexIndex[2] = HALF(26);
        out->normalIndex[0] = HALF(16);
        out->normalIndex[1] = HALF(20);
        out->normalIndex[2] = HALF(24);
        return 28;
    case 0x21010304:
        if (GetGraphDebug() == 2) bootPrintf(gTmdUnlitF3);
        RGB(0, 4);
        RGB(1, 4);
        RGB(2, 4);
        out->vertexIndex[0] = HALF(8);
        out->vertexIndex[1] = HALF(10);
        out->vertexIndex[2] = HALF(12);
        return 16;
    case 0x31010506:
        if (GetGraphDebug() == 2) bootPrintf(gTmdUnlitG3);
        RGB(0, 4);
        RGB(1, 8);
        RGB(2, 12);
        out->vertexIndex[0] = HALF(16);
        out->vertexIndex[1] = HALF(18);
        out->vertexIndex[2] = HALF(20);
        return 24;
    case 0x25010607:
        if (GetGraphDebug() == 2) bootPrintf(gTmdUnlitFT3);
        out->page = HALF(10);
        out->clut = HALF(6);
        UV(0);
        UV(1);
        UV(2);
        RGB(0, 16);
        RGB(1, 16);
        RGB(2, 16);
        out->vertexIndex[0] = HALF(20);
        out->vertexIndex[1] = HALF(22);
        out->vertexIndex[2] = HALF(24);
        return 28;
    case 0x35010809:
        if (GetGraphDebug() == 2) bootPrintf(gTmdUnlitGT3);
        out->page = HALF(10);
        out->clut = HALF(6);
        UV(0);
        UV(1);
        UV(2);
        out->vertexIndex[0] = HALF(28);
        out->vertexIndex[1] = HALF(30);
        out->vertexIndex[2] = HALF(32);
        RGB(0, 16);
        RGB(1, 20);
        RGB(2, 24);
        return 36;
    case 0x28000405:
        if (GetGraphDebug() == 2) bootPrintf(gTmdLitF4);
        RGB(0, 4);
        RGB(1, 4);
        RGB(2, 4);
        RGB(3, 4);
        out->vertexIndex[0] = HALF(10);
        out->vertexIndex[1] = HALF(12);
        out->vertexIndex[2] = HALF(14);
        out->vertexIndex[3] = HALF(16);
        out->normalIndex[0] = HALF(8);
        out->normalIndex[1] = HALF(8);
        out->normalIndex[2] = HALF(8);
        out->normalIndex[3] = HALF(8);
        return 20;
    case 0x38000508:
        if (GetGraphDebug() == 2) bootPrintf(gTmdLitG4);
        RGB(0, 4);
        RGB(1, 4);
        RGB(2, 4);
        RGB(3, 4);
        out->vertexIndex[0] = HALF(10);
        out->vertexIndex[1] = HALF(14);
        out->vertexIndex[2] = HALF(18);
        out->vertexIndex[3] = HALF(22);
        out->normalIndex[0] = HALF(8);
        out->normalIndex[1] = HALF(12);
        out->normalIndex[2] = HALF(16);
        out->normalIndex[3] = HALF(20);
        return 24;
    case 0x2C000709:
        if (GetGraphDebug() == 2) bootPrintf(gTmdLitFT4);
        out->page = HALF(10);
        out->clut = HALF(6);
        UV(0);
        UV(1);
        UV(2);
        UV(3);
        out->vertexIndex[0] = HALF(22);
        out->vertexIndex[1] = HALF(24);
        out->vertexIndex[2] = HALF(26);
        out->vertexIndex[3] = HALF(28);
        out->normalIndex[0] = HALF(20);
        out->normalIndex[1] = HALF(20);
        out->normalIndex[2] = HALF(20);
        out->normalIndex[3] = HALF(20);
        return 32;
    case 0x3C00080C:
        if (GetGraphDebug() == 2) bootPrintf(gTmdLitGT4);
        out->page = HALF(10);
        out->clut = HALF(6);
        UV(0);
        UV(1);
        UV(2);
        UV(3);
        out->vertexIndex[0] = HALF(22);
        out->vertexIndex[1] = HALF(26);
        out->vertexIndex[2] = HALF(30);
        out->vertexIndex[3] = HALF(34);
        out->normalIndex[0] = HALF(20);
        out->normalIndex[1] = HALF(24);
        out->normalIndex[2] = HALF(28);
        out->normalIndex[3] = HALF(32);
        return 36;
    case 0x29010305:
        if (GetGraphDebug() == 2) bootPrintf(gTmdUnlitF4);
        RGB(0, 4);
        RGB(1, 4);
        RGB(2, 4);
        RGB(3, 4);
        out->vertexIndex[0] = HALF(8);
        out->vertexIndex[1] = HALF(10);
        out->vertexIndex[2] = HALF(12);
        out->vertexIndex[3] = HALF(14);
        return 16;
    case 0x39010608:
        if (GetGraphDebug() == 2) bootPrintf(gTmdUnlitG4);
        RGB(0, 4);
        RGB(1, 8);
        RGB(2, 12);
        RGB(3, 16);
        out->vertexIndex[0] = HALF(20);
        out->vertexIndex[1] = HALF(22);
        out->vertexIndex[2] = HALF(24);
        out->vertexIndex[3] = HALF(26);
        return 28;
    case 0x2D010709:
        if (GetGraphDebug() == 2) bootPrintf(gTmdUnlitFT4);
        out->page = HALF(10);
        out->clut = HALF(6);
        UV(0);
        UV(1);
        UV(2);
        UV(3);
        RGB(0, 20);
        RGB(1, 20);
        RGB(2, 20);
        RGB(3, 20);
        out->vertexIndex[0] = HALF(24);
        out->vertexIndex[1] = HALF(26);
        out->vertexIndex[2] = HALF(28);
        out->vertexIndex[3] = HALF(30);
        return 32;
    case 0x3D010A0C:
        if (GetGraphDebug() == 2) bootPrintf(gTmdUnlitGT4);
        out->page = HALF(10);
        out->clut = HALF(6);
        UV(0);
        UV(1);
        UV(2);
        UV(3);
        out->vertexIndex[0] = HALF(36);
        out->vertexIndex[1] = HALF(38);
        out->vertexIndex[2] = HALF(40);
        out->vertexIndex[3] = HALF(42);
        RGB(0, 20);
        RGB(1, 24);
        RGB(2, 28);
        RGB(3, 32);
        return 44;
    default:
        bootPrintf(gTmdUnsupportedFormat, out->code & 0xFDFFFFFF);
        return -1;
    }
}
