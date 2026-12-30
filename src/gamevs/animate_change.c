#include "types.h"

extern int gVersusSelections[], gPreviousChoices[], gChangingPlayer, gVsChangeStep;
extern unsigned *gPlayerModels, *gPlayerModelPack, *gOpponentModelPack;
extern u8 gPlayerFlights[];
int unpackVersusChunk(unsigned, unsigned *, int);
void loadTextureAt(void *, int, int, int, ...);
void relocateTexturePack(unsigned *);
void setModelTexture(unsigned, int, int, int);
void GsMapModelingData(unsigned);
void GsLinkObject4(unsigned, void *, int);

void animateSelectionChange(int player) {
    static void *const states[] = { &&next, &&unpack, &&texture, &&relocate, &&map };
    register int i __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register unsigned *pack __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register unsigned *data __asm__("$18"); /* FAKE(asm): preserve register allocation */
    int side = player;
    register unsigned value __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register unsigned state __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int x __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int y __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register int w __asm__("$7"); /* FAKE(asm): preserve register allocation */
    /* FAKE(pad): fifth argument to loadTextureAt lives in the outgoing argument area. */
    volatile int paletteY; /* FAKE(expr): force field reload. */
    register unsigned source __asm__("$4"); /* FAKE(asm): preserve register allocation */

    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    value = gVersusSelections[side];
    state = (unsigned)gPlayerModels;
    source = *(unsigned *)((value << 2) + state + 16);
    data = (unsigned *)0x801C0000;
    if (side)
        pack = gOpponentModelPack;
    else
        pack = gPlayerModelPack;
    state = gVsChangeStep;
    value = 4;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    if (value < state)
        return;
    __asm__ volatile("" : : : "$2"); /* FAKE(asm): preserve load and argument order */
    value = state << 2;
    goto **(void **)((char *)states + value); /* FAKE(goto): retain shared dispatch tails. */
unpack:
    if (!unpackVersusChunk(source, data, 8192))
        return;
    goto next; /* FAKE(goto): retain shared dispatch tails. */
texture:
    if (side) {
        value = 488;
        source = data[4];
        paletteY = value;
        __asm__ volatile("" : : "r"(source) : "memory", "$5", "$6", "$7"); /* FAKE(asm): reload object fields */
        x = 704;
        y = 256;
        w = 16;
    } else {
        source = data[4];
        value = -1;
        paletteY = value;
        __asm__ volatile("" : : "r"(source) : "memory", "$5", "$6", "$7"); /* FAKE(asm): reload object fields */
        x = -1;
        y = -1;
        w = -1;
    }
    loadTextureAt((u8 *)data + source, x, y, w);
    for (i = 0; i < data[4] >> 2; i++)
        pack[i] = data[i];
    goto next; /* FAKE(goto): retain shared dispatch tails. */
relocate:
    relocateTexturePack(pack);
    if (side) {
        x = 27;
        source = pack[1];
        __asm__("" : "=r"(source) : "0"(source), "r"(x) : "$6"); /* FAKE(asm): preserve load and argument order */
        y = 16;
        setModelTexture(source, x, y, 488);
        x = 27;
        source = pack[2];
        __asm__("" : "=r"(source) : "0"(source), "r"(x) : "$6"); /* FAKE(asm): preserve load and argument order */
        y = 16;
        setModelTexture(source, x, y, 488);
        x = 27;
        source = pack[3];
        __asm__("" : "=r"(source) : "0"(source), "r"(x) : "$6"); /* FAKE(asm): preserve load and argument order */
        y = 16;
        setModelTexture(source, x, y, 488);
    }
next:
    gVsChangeStep++;
    return;
map:
    for (i = 0; i < 3; i++)
        GsMapModelingData(pack[i + 1] + 4);
    if (side)
        GsLinkObject4(pack[1] + 12, gPlayerFlights + 968 + 252, 0);
    else
        GsLinkObject4(pack[1] + 12, gPlayerFlights + 252, 0);
    value = gVersusSelections[side];
    gChangingPlayer = 0;
    gVsChangeStep = 0;
    gPreviousChoices[side] = value;
}
