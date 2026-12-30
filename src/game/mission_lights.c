#include "types.h"

extern void scaleMissionColor(int, int, int);
extern void GsSetLightMode(int);
extern void gsSetParallelLight(int, void *);
extern u8 gModelLight[];
extern int gCampaignStage;

void initMissionLights(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int ptr __asm__("$16");
    register int intensity __asm__("$17");
    register int temp __asm__("$3");
    register int value __asm__("$2");

    temp = gCampaignStage;
    __asm__("" : : "r"(temp) : "$2", "$17", "$31"); /* FAKE(asm): preserve load and argument order */
    if (temp == 3) {
        scaleMissionColor(1024, 1024, 1024);
        value = (int)gModelLight + 12;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        *(u8 *)value = 96;
        *(u8 *)(value + 1) = 96;
        *(u8 *)(value + 2) = 128;
    } else {
        scaleMissionColor(2048, 2048, 2048);
        temp = (int)gModelLight + 12;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        *(u8 *)temp = 255;
        *(u8 *)(temp + 1) = 255;
        *(u8 *)(temp + 2) = 255;
    }
    ptr = (int)gModelLight;
    __asm__("" : "=r"(ptr) : "0"(ptr)); /* FAKE(asm): preserve load and argument order */
    intensity = 80;
    *(int *)ptr = intensity;
    *(int *)(ptr + 4) = intensity;
    __asm__("" : : : "memory", "$2", "$4"); /* FAKE(asm): reload object fields */
    *(int *)(ptr + 8) = 100;
    __asm__("" : : : "memory", "$4", "$5"); /* FAKE(asm): reload object fields */
    gsSetParallelLight(0, (void *)ptr);
    *(int *)(ptr + 16) = 0;
    *(int *)(ptr + 20) = intensity;
    *(int *)(ptr + 24) = 0;
    *(u8 *)(ptr + 28) = 0;
    *(u8 *)(ptr + 29) = 0;
    *(u8 *)(ptr + 30) = 0;
    __asm__("" : : : "memory", "$4", "$5"); /* FAKE(asm): reload object fields */
    gsSetParallelLight(1, (void *)(ptr + 16));
    *(int *)(ptr + 32) = 0;
    *(int *)(ptr + 36) = intensity;
    *(int *)(ptr + 40) = 0;
    *(u8 *)(ptr + 44) = 0;
    *(u8 *)(ptr + 45) = 0;
    *(u8 *)(ptr + 46) = 0;
    __asm__("" : : : "memory", "$4", "$5"); /* FAKE(asm): reload object fields */
    gsSetParallelLight(2, (void *)(ptr + 32));
    GsSetLightMode(0);
}
