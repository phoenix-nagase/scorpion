typedef struct {int pad[12], active, rest[61];} SmallEntry;
extern SmallEntry gSmallObjects[];
extern void updateProjectile(SmallEntry *), updateShadow(SmallEntry *);

void updateSmallObjects(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int i __asm__("$16") = 0;
    register SmallEntry *list __asm__("$17") = gSmallObjects;
    register int kind __asm__("$3");

    do {
        kind = gSmallObjects[i].active;
        switch (kind) {
        case 1:
            updateProjectile((SmallEntry *)(i * 296 + (int)list));
            break;
        case 2:
            updateShadow((SmallEntry *)(i * 296 + (int)list));
            break;
        }
    } while (++i < 32);
}
