typedef unsigned char CardPort;
typedef struct { char name[24]; int size; char rest[12]; } CardEntry;
typedef int (*CardTransfer)(CardPort, char *, int, int, void *);

CardPort gSaveCardPort;
extern char gSaveCardPattern[], gSaveCardPath[];
extern unsigned gSaveCardTitle[];
extern unsigned gSaveCardPalette[], gSaveCardImageA[], gSaveCardImageB[], gSaveCardImageC[];
extern CardEntry gSaveCardEntries[];
extern CardTransfer gSaveCardRead, gSaveCardWrite;
extern int listMenuCard(CardPort, char *, CardEntry *), createMenuCardFile(CardPort, char *, unsigned short);
extern int loadMenuCard(CardPort), formatMenuCard(CardPort);

void initMenuCardHeader(unsigned *buffer) {
    unsigned char *p;
    p = (unsigned char *)buffer;
    do { *p++ = 0; } while (p < (unsigned char *)buffer + 4096);
    ((unsigned char *)buffer)[0] = 'S';
    ((unsigned char *)buffer)[1] = 'C';
#ifdef REGION_EUR
    ((unsigned char *)buffer)[2] = 0x11; /* one icon frame */
#else
    ((unsigned char *)buffer)[2] = 19;
#endif
    ((unsigned char *)buffer)[3] = 1;
    __builtin_memcpy((unsigned *)buffer + 4 / 4, gSaveCardTitle, 19);
    __builtin_memcpy((unsigned *)buffer + 96 / 4, gSaveCardPalette, 32);
    __builtin_memcpy((unsigned *)buffer + 128 / 4, gSaveCardImageA, 128);
#ifndef REGION_EUR
    __builtin_memcpy((unsigned *)buffer + 256 / 4, gSaveCardImageB, 128);
    __builtin_memcpy((unsigned *)buffer + 384 / 4, gSaveCardImageC, 128);
#endif
}

int createMenuSave(CardPort port, void *buffer) {
    int i, used, result;
    result = listMenuCard(port, gSaveCardPattern, gSaveCardEntries);
    if (result < 0) return result;
    used = 0;
    for (i = 0; i < result; i++) used += gSaveCardEntries[i].size;
    if ((used + 8191) / 8192 == 15) return -16;
    result = createMenuCardFile(port, gSaveCardPath, 1);
    if (result) return result;
    initMenuCardHeader(buffer);
    return gSaveCardWrite(port, gSaveCardPath, 0, 4096, buffer);
}

int cardPrepare(void *buffer) {
    int result;
    loadMenuCard(0);
    gSaveCardPort = 0;
    result = loadMenuCard(gSaveCardPort);
    if (result != -3) {
        if (result) return result;
        return -17;
    }
    result = formatMenuCard(gSaveCardPort);
    if (!result) return createMenuSave(gSaveCardPort, buffer);
    return result;
}

int cardRead(void *buffer) {
    int result;
    loadMenuCard(0);
    gSaveCardPort = 0;
    result = loadMenuCard(gSaveCardPort);
    if (result) return result;
    if (listMenuCard(gSaveCardPort, gSaveCardPath, gSaveCardEntries))
        return gSaveCardRead(gSaveCardPort, gSaveCardPath, 0, 4096, buffer);
    return createMenuSave(gSaveCardPort, buffer);
}

int cardWrite(void *buffer) {
    loadMenuCard(0);
    gSaveCardPort = 0;
    return gSaveCardWrite(gSaveCardPort, gSaveCardPath, 0, 4096, buffer);
}
