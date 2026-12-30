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

extern int gSecondFlightObject, gStartPlayer, gFlightButtons, gMotionYLimit;
extern int gFlightScale;
extern char gTerrainView[], gViewDistance[], gGridTransforms[], gGridCoordinates[];
extern char gObjectTransforms[], gObjectCoordinates[], gMissileTransforms[], gMissileCoordinates[];
extern char gPlayerFlightX[], gPlayerFlights[], D_800DBFA4[], D_800DC004[];
extern char gEffects[], gEffectLive[], gObjects[], gFlightParticles[];
extern short gEffectTemplate[];
extern HudSprite gWorldSprites[], gWorldLight, gLightSprites[];
extern int gFlightObjects[];
extern void initVersusLights(void), mapFlightModels(void);
extern void initTransform(void *, int), gsInitCoordinate(void *, void *);
extern void clearObjectHeader(void *), initGrid(void);

#define WORD(addr) (*(int *)(addr))
#define SPRITE(array) (*(HudSprite *)((int)(array) + temp))

void initVersusWorld(void) {
    volatile int pad[8]; /* FAKE(pad): retain the original frame */
    short positions[18] = {-40,-5000,-2048,40,-5000,2048,0,-5000,-8192,0,-3533,0,0,-3533,0,0,-5000,8192};
    volatile int gap[3]; /* FAKE(pad): retain the original frame */
    /* FAKE(asm): preserve the original register allocation */
    register int offset __asm__("$16");
    register int i __asm__("$17");
    register int base __asm__("$18");
    register int coords __asm__("$19");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");
    register int e __asm__("$7");
    register int t __asm__("$8");
    register int u __asm__("$9");
    register int page __asm__("$10");
    register int attr __asm__("$11");
    register HudSprite *sprite __asm__("$4");
    register u16 *def __asm__("$5");

    initVersusLights();
    initTransform(gTerrainView, 0);
    offset = (int)gViewDistance;
    __asm__("" : "=r"(offset) : "0"(offset)); /* FAKE(asm): preserve load and argument order */
    i = 0x100000;
    WORD(offset) = i;
    WORD(offset + 0x24) = 0;
    value = 4096;
    WORD(offset + 0x2C) = value;
    initTransform((void *)(offset + 0xB4), 0);
    WORD(offset + 0xC4) = i;
    WORD(offset + 0xE8) = 0;
    value = 4096;
    WORD(offset + 0xF0) = value;
    gFlightScale = 10000;
    gMotionYLimit = -65536;
    gFlightButtons = 0;
    i = 0;
    mapFlightModels();
    coords = (int)gGridTransforms;
    base = (int)gGridCoordinates;
    __asm__("" : "=r"(coords), "=r"(base) : "0"(coords), "1"(base)); /* FAKE(asm): preserve load and argument order */
    do {
        value = i * 7;
        offset = value * 28;
        initTransform((void *)(offset + coords), 128);
        gsInitCoordinate(0, (void *)(offset + base));
        WORD(gGridCoordinates + offset) = 0;
    } while (++i < 200);
    i = 0;
    base = (int)gObjectTransforms;
    coords = (int)gObjectCoordinates;
    __asm__("" : "=r"(coords), "=r"(base) : "0"(coords), "1"(base)); /* FAKE(asm): preserve load and argument order */
    do {
        value = i * 7;
        offset = value * 56;
        initTransform((void *)(offset + base), 128);
        a = base - 72;
        clearObjectHeader((void *)(a + offset));
        gsInitCoordinate(0, (void *)(offset + coords));
        WORD(gObjectCoordinates + offset) = 0;
        WORD(gObjectCoordinates + offset + 96) = 0;
        WORD(gObjectTransforms + offset - 4) = -1;
    } while (++i < 63);
    i = 0;
    base = (int)gMissileTransforms;
    coords = (int)gMissileCoordinates;
    __asm__("" : "=r"(coords), "=r"(base) : "0"(coords), "1"(base)); /* FAKE(asm): preserve load and argument order */
    do {
        offset = i * 296;
        initTransform((void *)(offset + base), 128);
        a = base - 72;
        clearObjectHeader((void *)(a + offset));
        gsInitCoordinate(0, (void *)(offset + coords));
        WORD(gMissileCoordinates + offset) = 0;
        gMissileCoordinates[offset + 96] = 0;
    } while (++i < 16);
    initTransform(gPlayerFlightX, 128);
    a = (int)gPlayerFlights;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    i = 0;
    clearObjectHeader((void *)a);
    gsInitCoordinate(0, D_800DBFA4);
    offset = (int)D_800DC004;
    __asm__("" : "=r"(offset) : "0"(offset)); /* FAKE(asm): preserve load and argument order */
    WORD(offset - 96) = 0;
    WORD(offset) = 0;
    initTransform((void *)(offset + 772), 128);
    clearObjectHeader((void *)(offset + 700));
    gsInitCoordinate(0, (void *)(offset + 872));
    WORD(offset + 872) = 0;
    WORD(offset + 968) = 0;
    base = (int)gEffects;
    __asm__("" : "=r"(base) : "0"(base)); /* FAKE(asm): preserve load and argument order */
    do {
        offset = i * 164;
        clearObjectHeader((void *)(offset + base));
        gEffectLive[offset] = 0;
    } while (++i < 64);

    i = 0;
    def = (u16 *)gEffectTemplate;
    t = (int)gWorldSprites;
    c = 64;
    e = 0x50000000;
    __asm__("" : "=r"(def), "=r"(t) : "0"(def), "1"(t)); /* FAKE(asm): preserve load and argument order */
    do {
        temp = i << 3;
        value = def[0];
        temp = (temp + i) << 2;
        SPRITE(gWorldSprites).tpage = value;
        SPRITE(gWorldSprites).u = *(u8 *)(def + 1);
        SPRITE(gWorldSprites).v = *(u8 *)(def + 2);
        value = def[3];
        sprite = (HudSprite *)(temp + t);
        sprite->w = value;
        SPRITE(gWorldSprites).mx = (unsigned)value >> 1;
        value = def[4];
        sprite->h = value;
        SPRITE(gWorldSprites).my = (unsigned)value >> 1;
        SPRITE(gWorldSprites).cx = def[5];
        value = def[6];
        i++;
        SPRITE(gWorldSprites).cy = value;
        sprite->b = c;
        sprite->g = c;
        SPRITE(gWorldSprites).r = c;
        SPRITE(gWorldSprites).attribute = e;
    } while (i < 16);

    value = (int)&gWorldLight.w;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    ((short *)value)[0] = 64;
    ((short *)value)[1] = 64;
    WORD(value - 8) = 0;
    ((short *)value)[2] = 22;
    ((u8 *)value)[6] = 64;
    ((u8 *)value)[7] = 128;
    ((u8 *)value)[14] = 128;
    ((u8 *)value)[13] = 128;
    ((u8 *)value)[12] = 128;
    a = 32;
    ((short *)value)[4] = a;
    ((short *)value)[5] = 490;
    ((short *)value)[9] = a;
    ((short *)value)[8] = a;
    ((short *)value)[11] = 1536;
    ((short *)value)[10] = 1536;
    i = 0;
    c = 32;
    attr = 0x50000000;
    page = 5;
    u = 208;
    t = 224;
    e = (int)gLightSprites;
    b = 16;
    __asm__("" : "=r"(e) : "0"(e)); /* FAKE(asm): preserve load and argument order */
    do {
        temp = i * 36;
        SPRITE(gLightSprites).w = c;
        SPRITE(gLightSprites).h = c;
        SPRITE(gLightSprites).attribute = attr;
        SPRITE(gLightSprites).tpage = page;
        SPRITE(gLightSprites).u = u;
        SPRITE(gLightSprites).v = t;
        sprite = (HudSprite *)(temp + e);
        sprite->b = b;
        sprite->g = b;
        SPRITE(gLightSprites).r = b;
        value = 48;
        SPRITE(gLightSprites).cx = value;
        value = 490;
        SPRITE(gLightSprites).cy = value;
        sprite->my = b;
        SPRITE(gLightSprites).mx = b;
        value = ((i ^ 7) << 10) + 1024;
        sprite->scaley = value;
        SPRITE(gLightSprites).scalex = value;
    } while (++i < 8);
    i = 0;
    initGrid();
    temp = (int)gFlightObjects;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    value = (int)gPlayerFlights;
    WORD(temp) = value;
    value += 968;
    WORD(temp + 4) = value;
    b = 2;
    e = (int)gFlightObjects;
    c = (int)gObjects;
    __asm__("" : "=r"(e), "=r"(c) : "0"(e), "1"(c)); /* FAKE(asm): preserve load and argument order */
    do {
        a = (b << 2) + e;
        temp = i * 7;
        value = temp * 56;
        WORD(a) = value + c;
        i++;
        b++;
    } while (i < 63);
    i = 0;
    c = (int)gFlightObjects;
    a = -1;
    b = 2;
    __asm__("" : "=r"(c) : "0"(c)); /* FAKE(asm): preserve load and argument order */
    do {
        temp = (i << 2) + c;
        value = WORD(temp);
        WORD(value + 8) = i;
        value = WORD(temp);
        WORD(value + 16) = a;
        WORD(value + 12) = a;
        WORD(value + 24) = a;
        value = WORD(temp);
        i++;
        WORD(value) = b;
    } while (i < 65);
    value = gFlightObjects[0];
    i = 0;
    WORD(value) = 0;
    temp = gSecondFlightObject;
    a = (int)gFlightParticles;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    WORD(temp) = 1;
    do {
        value = i * 48;
        temp = value + a;
        *(u8 *)(temp + 13) = 0;
        gFlightParticles[value + 12] = 0;
    } while (++i < 64);

    a = gStartPlayer;
    c = (int)positions;
    temp = a * 12;
    temp = c + temp;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    value = *(short *)temp;
    b = (int)gPlayerFlightX;
    __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
    WORD(b) = value << 12;
    WORD(b + 4) = ((short *)temp)[1] << 12;
    value = ((short *)temp)[2];
    a = (a << 1) + 1;
    WORD(b + 20) = 0;
    WORD(b + 24) = 0;
    WORD(b + 28) = 0;
    WORD(b + 8) = value << 12;
    WORD(b - 32) = 1;
    value = a * 6;
    c += value;
    __asm__("" : "=r"(c) : "0"(c)); /* FAKE(asm): preserve load and argument order */
    WORD(b + 968) = ((short *)c)[0] << 12;
    WORD(b + 972) = ((short *)c)[1] << 12;
    value = ((short *)c)[2];
    WORD(b + 988) = 0;
    WORD(b + 996) = 0;
    WORD(b + 976) = value << 12;
    WORD(b + 992) = 0xB4000;
    WORD(b + 936) = 2;
}
