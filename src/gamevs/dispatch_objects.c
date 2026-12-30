#include "types.h"

typedef struct {
    u8 pad00[0x30];
    int kind, active;
    u8 pad38[0x150];
} VsLargeObject;

extern VsLargeObject gObjects[];
void updateVsMissile(VsLargeObject *);
void vsObjectNoop(VsLargeObject *);

void dispatchVsObjects(void) {
    int i;
    for (i = 0; i < 63; i++) {
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        {
            register int scale __asm__("$2") = i * 7; /* FAKE(asm): preserve register allocation */
            register int offset __asm__("$3"); /* FAKE(asm): preserve register allocation */
            __asm__("" : "=r"(scale) : "0"(scale)); /* FAKE(asm): preserve load and argument order */
            offset = scale * 56;
            if (!(*(VsLargeObject *)((char *)gObjects + offset)).active)
                continue;
            switch ((*(VsLargeObject *)((char *)gObjects + offset)).kind) {
            case 0:
                offset = i * 7;
                scale = (offset << 3) - offset;
                scale <<= 3;
                (*(VsLargeObject *)((char *)gObjects + scale)).active = 0;
                break;
            case 16:
                scale = i * 7;
                __asm__("" : "=r"(scale) : "0"(scale)); /* FAKE(asm): preserve load and argument order */
                updateVsMissile((VsLargeObject *)((char *)gObjects + scale * 56));
                break;
            case 17:
                scale = i * 7;
                __asm__("" : "=r"(scale) : "0"(scale)); /* FAKE(asm): preserve load and argument order */
                vsObjectNoop((VsLargeObject *)((char *)gObjects + scale * 56));
                break;
            }
        }
    }
}
