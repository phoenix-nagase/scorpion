typedef struct {
    int fields[41];
} SelectEffect;
extern SelectEffect gEffects[];
extern int D_80086584[];
void selectionHook(SelectEffect *);
void animateSelectionTint(SelectEffect *);
void animateSelectionFade(SelectEffect *);
void setPlayerTint(SelectEffect *);
void setSharedTint(SelectEffect *);
void tintSelection(SelectEffect *);
void setVersusSpriteIndex(SelectEffect *);

void dispatchSelectionEffects(void) {
    static void *const states[] = { &&hook, &&tint, &&fade, &&player, &&shared, &&selection, &&sprite };
    register int value __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int tmp __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int i __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register SelectEffect *effects __asm__("$17"); /* FAKE(asm): preserve register allocation */

    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    i = 0;
    effects = gEffects;
    for (; i < 64; i++) {
        __asm__ volatile("" : : : "$2"); /* FAKE(asm): preserve load and argument order */
        value = i * 164;
        value = *(int *)((char *)D_80086584 + value);
        tmp = value - 1;
        value = 6;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        if ((unsigned)value < (unsigned)tmp)
            continue;
        value = tmp << 2;
        goto **(void **)((char *)states + value); /* FAKE(goto): retain shared dispatch tails. */
hook:
        selectionHook((SelectEffect *)(i * 164 + (int)effects));
        continue;
tint:
        animateSelectionTint((SelectEffect *)(i * 164 + (int)effects));
        continue;
fade:
        animateSelectionFade((SelectEffect *)(i * 164 + (int)effects));
        continue;
player:
        setPlayerTint((SelectEffect *)(i * 164 + (int)effects));
        continue;
shared:
        setSharedTint((SelectEffect *)(i * 164 + (int)effects));
        continue;
selection:
        tintSelection((SelectEffect *)(i * 164 + (int)effects));
        continue;
sprite:
        setVersusSpriteIndex((SelectEffect *)(i * 164 + (int)effects));
        continue;
    }
}
