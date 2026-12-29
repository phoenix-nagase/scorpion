#include "cd_command.h"

int CdControl(u8 cmd, DiscPos *param, u8 *result) {
    return control(cmd, (u8 *)param, result, 0) + 1;
}

int CdControlF(u8 cmd, u8 *param) {
    return control(cmd, param, 0, 1) + 1;
}

int CdControlB(u8 cmd, u8 *param, u8 *result) {
    return !control(cmd, param, result, 0) ? cdWaitCommand(0, result) == 2 : 0;
}
