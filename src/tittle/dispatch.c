#include "menu_script.h"

extern int gTitleRenderState;

void runTitleScript(MenuObject *obj) {
    int args[4], i, result;
    gMenuScript = obj->script->head;
    result = 1;
    while (gMenuScript) {
        while (result & 1) {
            for (i = 0; i < gMenuOpcodes[gMenuScript->code[gMenuScript->pc]].argCount; i++) {
                args[i] = gMenuScript->code[i + gMenuScript->pc + 1];
            }
            result = gMenuOpcodes[gMenuScript->code[gMenuScript->pc]].handler(obj, args[0], args[1], args[2]);
        }
        if (!(obj->flags & 2)) break;
        __asm__(""); /* FAKE(asm): retain the flag test delay slot */
        if (gTitleRenderState == 1) break;
        gMenuScript = gMenuScript->next;
        result = 1;
    }
}
