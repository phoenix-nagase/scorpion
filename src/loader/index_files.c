#include "types.h"

typedef struct {
    char *name;
    int address;
    u8 type;
} LoaderSearch;

typedef struct {
    u8 pos[4];
    unsigned size;
    char name[16];
} LoaderResult;

extern u8 *gLoaderState;
u8 *gFileIndex;
extern char gLoaderSearchError[];
int CdSearchFile(LoaderResult *, char *);
void bootPrintf(char *, ...);
void biosB0_38(int);

void indexLoaderFiles(LoaderSearch *list, unsigned count) {
    LoaderResult file;
    int pad[2]; /* FAKE(pad): retain file search scratch space. */
    register u8 *state __asm__("$3") = gLoaderState; /* FAKE(asm): preserve register allocation */
    register LoaderSearch *item __asm__("$20") = list; /* FAKE(asm): preserve register allocation */
    register unsigned size __asm__("$21") = count; /* FAKE(asm): preserve register allocation */
    register unsigned i __asm__("$18"); /* FAKE(asm): preserve register allocation */
    register u8 *record __asm__("$19"); /* FAKE(asm): preserve register allocation */
    register u8 *sector __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register u8 *type __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register unsigned v __asm__("$2"); /* FAKE(asm): preserve register allocation */
    v = (unsigned)state + 500;
    __asm__ volatile("" : "=r"(v) : "0"(v) : "$18"); /* FAKE(asm): preserve load and argument order */
    record = (u8 *)v;
    __asm__ volatile("" : "=r"(record) : "0"(record)); /* FAKE(asm): preserve load and argument order */
    gFileIndex = record;
    i = 0;
    if (size) {
        sector = state + 514;
        type = &list->type;
        do {
            if (!CdSearchFile(&file, item->name)) {
                bootPrintf(gLoaderSearchError, item->name);
                biosB0_38(-1);
            }
            *(u16 *)record = i;
            *(int *)(sector - 6) = *(int *)(type - 4);
            sector[-10] = *type;
            v = file.size;
            i++;
            *(u16 *)(sector - 8) = (v + 2047) >> 11;
            v = file.pos[0];
            item++;
            sector[-2] = v;
            v = file.pos[1];
            record += 16;
            sector[-1] = v;
            v = file.pos[2];
            type += 12;
            *sector = v;
            sector += 16;
        } while (i < size);
    }
}
