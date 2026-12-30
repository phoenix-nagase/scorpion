extern void cardWait(void);
extern int cardWriteSector(int, int, void *);

int clearMenuCardSector(int port) {
    cardWait();
    return cardWriteSector(port, 63, 0);
}
