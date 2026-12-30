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

extern int gCueState, gCueTimer, gFlightButtons, gMotionYLimit;
extern int gCampaignStage, gFlightScale;
extern char gTerrainView[], gViewDistance[], gGridTransforms[], gGridCoordinates[];
extern char gObjectTransforms[], gObjectCoordinates[], gMissileTransforms[], gMissileCoordinates[];
extern char gRangeOrigin[], gPlayerFlights[], gPlayerCoordinates[], D_800EEAF4[];
extern char gEffects[], gEffectLive[], gObjects[], gFlightParticles[];
extern short gEffectTemplate[];
extern HudSprite gWorldSprites[], gWorldLight, gLightSprites[];
extern int gFlightObjects[];
extern int firstFlightObject __asm__("gFlightObjects"); /* FAKE(asm): address the first slot independently */
extern void initMissionLights(void), mapFlightModels(void), loadMissionPlacement(void);
extern void initTransform(void *, int), gsInitCoordinate(void *, void *);
extern void clearObjectHeader(void *), initGrid(void);

#define WORD(addr) (*(int *)(addr))
#define SPRITE(array) (*(HudSprite *)((int)(array) + temp))

void initMissionWorld(void) {
    volatile int pad[4]; /* FAKE(pad): retain the original frame */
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

    gCueState = 0;
    gCueTimer = -1;
    i = 0;
    initMissionLights();
    initTransform(gTerrainView, 0);
    temp = (int)gViewDistance;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    WORD(temp) = 0x100000;
    WORD(temp + 0x24) = 0;
    WORD(temp + 0x2C) = 4096;
    gFlightScale = 10000;
    gMotionYLimit = -65536;
    gFlightButtons = 0;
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
    initGrid();
    base = (int)gObjectTransforms;
    coords = (int)gObjectCoordinates;
    __asm__("" : "=r"(coords), "=r"(base) : "0"(coords), "1"(base)); /* FAKE(asm): preserve load and argument order */
    do {
        offset = i * 412;
        initTransform((void *)(offset + base), 128);
        a = base - 72;
        clearObjectHeader((void *)(a + offset));
        gsInitCoordinate(0, (void *)(offset + coords));
        WORD(gObjectCoordinates + offset) = 0;
        WORD(gObjectCoordinates + offset + 96) = 0;
        WORD(gObjectTransforms + offset - 4) = -1;
        WORD(gObjectTransforms + offset + 264) = 65536;
        WORD(gObjectTransforms + offset + 268) = -50680;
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
    } while (++i < 32);
    initTransform(gRangeOrigin, 128);
    a = (int)gPlayerFlights;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    i = 0;
    clearObjectHeader((void *)a);
    gsInitCoordinate(0, gPlayerCoordinates);
    offset = (int)D_800EEAF4;
    __asm__("" : "=r"(offset) : "0"(offset)); /* FAKE(asm): preserve load and argument order */
    WORD(offset - 96) = 0;
    WORD(offset) = 0;
    WORD(offset - 16) = 128;
    initTransform((void *)(offset + 236), 128);
    clearObjectHeader((void *)(offset + 164));
    gsInitCoordinate(0, (void *)(offset + 336));
    WORD(offset + 336) = 0;
    WORD(offset + 432) = 0;
    base = (int)gEffects;
    __asm__("" : "=r"(base) : "0"(base)); /* FAKE(asm): preserve load and argument order */
    do {
        offset = i * 164;
        clearObjectHeader((void *)(offset + base));
        gEffectLive[offset] = 0;
    } while (++i < 96);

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

    a = (int)&gWorldLight.w;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    ((short *)a)[0] = 64;
    ((short *)a)[1] = 64;
    ((short *)a)[2] = 22;
    ((u8 *)a)[6] = 64;
    ((u8 *)a)[7] = 128;
    ((u8 *)a)[14] = 128;
    ((u8 *)a)[13] = 128;
    ((u8 *)a)[12] = 128;
    temp = 32;
    ((short *)a)[4] = temp;
    ((short *)a)[9] = temp;
    ((short *)a)[8] = temp;
    temp = gCampaignStage;
    WORD(a - 8) = 0;
    ((short *)a)[5] = 490;
    if (temp != 3) {
        ((short *)a)[11] = 1536;
        ((short *)a)[10] = 1536;
    } else {
        temp = (int)&gWorldLight.scalex;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        ((short *)temp)[1] = 4096;
        ((short *)temp)[0] = 4096;
    }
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
    firstFlightObject = (int)gPlayerFlights;
    a = 1;
    i = 0;
    c = (int)gFlightObjects;
    b = (int)gObjects;
    __asm__("" : "=r"(c), "=r"(b) : "0"(c), "1"(b)); /* FAKE(asm): preserve load and argument order */
    do {
        value = (a << 2) + c;
        temp = i * 412;
        WORD(value) = temp + b;
        i++;
        a++;
    } while (i < 63);
    i = 0;
    b = (int)gFlightObjects;
    a = -1;
    c = 2;
    __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
    do {
        value = (i << 2) + b;
        temp = WORD(value);
        WORD(temp + 8) = i;
        value = WORD(value);
        WORD(value + 16) = a;
        WORD(value + 12) = a;
        WORD(value + 24) = a;
        if (!i) {
            __asm__("" : "=r"(i) : "0"(i)); /* FAKE(asm): preserve load and argument order */
            value = WORD(b);
            WORD(value) = 0;
        } else {
            value = WORD((i << 2) + b);
            WORD(value) = c;
        }
    } while (++i < 64);
    i = 0;
    a = (int)gFlightParticles;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    do {
        value = i * 48;
        temp = value + a;
        *(u8 *)(temp + 13) = 0;
        gFlightParticles[value + 12] = 0;
    } while (++i < 16);
    loadMissionPlacement();
}
