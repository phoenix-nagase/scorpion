extern char gSelectionPrompt[], gSelectionPromptHint[];
extern volatile unsigned short gScorePortPressed[];
extern void func_80028160(int, int, char *);

int showSelectionPrompt(void) {
    func_80028160(32, 40, gSelectionPrompt);
    func_80028160(230, 360, gSelectionPromptHint);
    if (gScorePortPressed[0] & 0x820) return 1;
    if (gScorePortPressed[0] & 0x50) return 2;
    return 0;
}
