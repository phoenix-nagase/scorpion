#include "cd_command.h"

int CdRead2(int mode) {
    u8 param = mode;
    control(14, &param, 0, 0);
    if (mode & 0x100) {
        cdSetInterrupt(3, cdStreamDma);
        gCdReadyCallback = cdStreamReady;
        return control(27, 0, 0, 0) + 1;
    }
    return control(27, 0, 0, 0) + 1;
}
