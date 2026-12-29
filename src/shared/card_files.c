extern void openCardEvents(void), clearCardEvents(void), clearCardHwEvents(void), disableCardEvents(void);
extern int cardInfo(unsigned char), cardLoad(unsigned char);
extern int waitCardEvents(void), waitCardHwEvents(void), clearMenuCardSector(unsigned char);
extern int gCardResult, gCardLoadResult;
extern short gCardLoaded[], gCardLoaded2;

int loadMenuCard(unsigned char port) {
    int index;
    openCardEvents();
    clearCardEvents();
    cardInfo(port);
    waitCardEvents();
    index = port != 0;
    if (!gCardLoaded[index] || gCardResult == -3) {
        clearCardHwEvents();
        while (!clearMenuCardSector(port)) {}
        waitCardHwEvents();
        clearCardEvents();
        cardLoad(port);
        gCardLoadResult = waitCardEvents();
        gCardLoaded[index] = 1;
    }
    disableCardEvents();
    return gCardResult ? gCardResult : gCardLoadResult;
}

extern char gCardName[], gCardPath0[], gCardPath1[];
extern int gCardFile;
extern char *cardCopy(char *, const char *), *cardAppend(char *, const char *);
extern int cardOpen(char *, int), cardClose(int), cardSeek(int, int, int);
extern int cardFirstFile(char *, void *), cardNextFile(void *);
extern int cardFormat(char *), cardDelete(char *), cardCheck(char *);
extern int cardFileRead(int, void *, int), cardFileWrite(int, void *, int);
extern void openCardCallbacks(void), cardOnDone(void);

#define CARD_PATH(port) ((port) == 0 ? gCardPath0 : gCardPath1)
#define CARD_NAME(port, name) cardAppend(cardCopy(gCardName, CARD_PATH(port)), name)

int listMenuCard(unsigned char port, char *pattern, char *entries) {
    int count = 0;
    int result = loadMenuCard(port);
    if (result) return result;
    if (cardFirstFile(CARD_NAME(port, pattern), entries)) {
        count = 1;
        for (;;) {
            entries += 40;
            if (!cardNextFile(entries)) break;
            count++;
        }
    }
    return count;
}


int formatMenuCard(unsigned char port) {
    loadMenuCard(port);
    if (gCardResult) return gCardResult;
    *(port ? &gCardLoaded2 : &gCardLoaded[0]) = 0;
    return cardFormat(CARD_PATH(port)) ? 0 : -4;
}

extern void cardWait(void);
extern int cardWriteSector(unsigned char, int, void *);

int eraseMenuCard(unsigned char port) {
    unsigned char block[128];
    int i;
    for (i = 0; i < 128; i++) block[i] = 255;
    openCardEvents();
    cardWait();
    for (i = 0; i < 960; i++) {
        clearCardHwEvents();
        cardWriteSector(port, i, block);
        if (waitCardHwEvents()) break;
    }
    *(port ? &gCardLoaded2 : &gCardLoaded[0]) = 0;
    disableCardEvents();
    return gCardResult;
}

int createMenuCardFile(unsigned char port, char *name, unsigned short blocks) {
    int result = loadMenuCard(port);
    if (result) return result;
    gCardFile = cardOpen(CARD_NAME(port, name), (blocks << 16) | 0x200);
    if (gCardFile < 0) return -7;
    cardClose(gCardFile);
    return 0;
}

int deleteMenuCardFile(unsigned char port, char *name) {
    int result = loadMenuCard(port);
    if (result) return result;
    return cardDelete(CARD_NAME(port, name)) ? 0 : -4;
}

int checkMenuCardFile(unsigned char port, char *name) {
    int result = loadMenuCard(port);
    if (result) return result;
    return cardCheck(CARD_NAME(port, name)) ? 0 : -4;
}

int readMenuCardFile(unsigned char port, char *name, int sector, int length, void *buffer) {
    int count;
    gCardFile = cardOpen(CARD_NAME(port, name), 0x1);
    if (gCardFile < 0) return -8;
    if (cardSeek(gCardFile, sector << 7, 0) < 0) return -4;
    count = cardFileRead(gCardFile, buffer, length);
    cardClose(gCardFile);
    return count == length ? 0 : -5;
}

int writeMenuCardFile(unsigned char port, char *name, int sector, int length, void *buffer) {
    int count;
    gCardFile = cardOpen(CARD_NAME(port, name), 0x2);
    if (gCardFile < 0) return -8;
    if (cardSeek(gCardFile, sector << 7, 0) < 0) return -4;
    count = cardFileWrite(gCardFile, buffer, length);
    cardClose(gCardFile);
    return count == length ? 0 : -6;
}

int beginMenuCardRead(unsigned char port, char *name, int sector, int length, void *buffer) {
    gCardFile = cardOpen(CARD_NAME(port, name), 0x8005);
    if (gCardFile < 0) return -8;
    if (cardSeek(gCardFile, sector << 7, 0) < 0) return -4;
    openCardCallbacks();
    if (cardFileRead(gCardFile, buffer, length) < 0) {
        cardOnDone();
        return -5;
    }
    return 0;
}

int beginMenuCardWrite(unsigned char port, char *name, int sector, int length, void *buffer) {
    gCardFile = cardOpen(CARD_NAME(port, name), 0x8006);
    if (gCardFile < 0) return -8;
    if (cardSeek(gCardFile, sector << 7, 0) < 0) return -4;
    openCardCallbacks();
    if (cardFileWrite(gCardFile, buffer, length) < 0) {
        cardOnDone();
        return -6;
    }
    return 0;
}
