#ifndef MENU_SCRIPT_H
#define MENU_SCRIPT_H

typedef struct MenuObject {
    unsigned int flags;
    int mode;
    int offsetX;
    int offsetY;
    int value;
    int x;
    int y;
    struct MenuObject *parent;
    int state;
    int unknown;
    struct MenuChain *first;
    struct MenuChain *script;
    int count;
    void *parts;
} MenuObject;

typedef struct MenuChain {
    struct MenuChain *next;
    struct MenuScript *head;
} MenuChain;

typedef struct MenuScript {
    struct MenuScript *next;
    const int *code;
    int pc;
    int counter;
    int loopStart;
    int loopCount;
} MenuScript;

typedef struct {
    int (*handler)();
    int argCount;
} MenuOpcode;

extern MenuObject gMenuObjects[];
extern MenuScript *gMenuScript;
extern const MenuOpcode gMenuOpcodes[];

#define ADVANCE() (gMenuScript->pc += 1 + gMenuOpcodes[gMenuScript->code[gMenuScript->pc]].argCount)

#endif
