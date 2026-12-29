#include "types.h"

typedef struct {
    u8 pad00[0x30];
    int state, active, field38, field3C;
    u8 pad40[0x15C];
} DispatchObject;
extern DispatchObject gObjects[];
extern void updatePlayerObject(DispatchObject *);
extern void updateEnemyObject(DispatchObject *);
extern void updateLinkedEffect(DispatchObject *);
extern void updateGroundUnit(DispatchObject *);
extern void updateGuidedMissile(DispatchObject *);
extern void updateProjectileObject(DispatchObject *);
extern void updateObject21(DispatchObject *);
extern void updateAttack(DispatchObject *);
extern void updateWingObject(DispatchObject *);
extern void updateMissile(DispatchObject *);

void updateObjects(void) {
    static void *const states[] = {
        &&clear, &&player, &&next, &&next, &&next, &&next,
        &&next, &&next, &&next, &&next, &&next, &&next,
        &&next, &&next, &&next, &&next, &&enemy, &&linked,
        &&ground, &&guided, &&projectile, &&extra, &&attack, &&wing,
        &&missile,
    };
    /* FAKE(asm): preserve the original register allocation */
    register int state __asm__("$3"), index __asm__("$2");
    register int offset __asm__("$4");
    register int i __asm__("$16") = 0;
    register DispatchObject *base __asm__("$17") = gObjects;
    __asm__("" : "=r"(base) : "0"(base)); /* FAKE(asm): preserve load and argument order */

    for (; i < 63; i++) {
        if (!gObjects[i].active) continue;
        index = 24;
        state = gObjects[i].state;
        __asm__("" : "=r"(index) : "0"(index)); /* FAKE(asm): preserve load and argument order */
        if ((unsigned)state > (unsigned)index) continue;
        index = state << 2;
        goto **(void **)((char *)states + index); /* FAKE(goto): reproduce the indexed state dispatch */
    clear:
        base[i].active = 0;
        gObjects[i].field3C = 0;
        continue;
    player:
        offset = i * sizeof(*base);
        updatePlayerObject((DispatchObject *)(offset + (int)base));
        continue;
    enemy:
        offset = i * sizeof(*base);
        updateEnemyObject((DispatchObject *)(offset + (int)base));
        continue;
    linked:
        offset = i * sizeof(*base);
        updateLinkedEffect((DispatchObject *)(offset + (int)base));
        continue;
    ground:
        offset = i * sizeof(*base);
        updateGroundUnit((DispatchObject *)(offset + (int)base));
        continue;
    guided:
        offset = i * sizeof(*base);
        updateGuidedMissile((DispatchObject *)(offset + (int)base));
        continue;
    projectile:
        offset = i * sizeof(*base);
        updateProjectileObject((DispatchObject *)(offset + (int)base));
        continue;
    extra:
        offset = i * sizeof(*base);
        updateObject21((DispatchObject *)(offset + (int)base));
        continue;
    attack:
        offset = i * sizeof(*base);
        updateAttack((DispatchObject *)(offset + (int)base));
        continue;
    wing:
        offset = i * sizeof(*base);
        updateWingObject((DispatchObject *)(offset + (int)base));
        continue;
    missile:
        offset = i * sizeof(*base);
        updateMissile((DispatchObject *)(offset + (int)base));
    next:
        continue;
    }
}
