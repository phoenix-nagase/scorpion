# Japanese menu functions

Run `.venv/bin/python regional/jpn/menus/verify.py` after the US build,
Japanese secondary comparisons and Japanese SDK verification. The
result in `build/reg-jmenus/exact.tsv` excludes previously verified
ranges, including the SDK pass.

[Functions](functions.tsv) lists the program, Japanese address, function
name, compiler mode and source unit. The US mode reuses a built object.
Other modes compile the same source with GCC 2.6.3 and `-G0`.
`early` and `late` enable the first or second scheduling pass at
`-O1` with delayed branches. `delayed` enables delayed branches alone.
`before` and `after` keep only the corresponding scheduling pass at
`-O2`, while `ordered` disables both. The `-return` suffix also applies
the existing [epilogue pass](../../../scripts/epilogue.py).

[Symbol addresses](symbols.tsv) come from aligning relocation fields
in the matching instruction sequences. Calls to identical allocation
helpers distinguish their entry points. The verifier links with fixed
addresses and checks every byte of each whole function using its
compiled size. Each placement is independent. Sibling functions within
a unit can need different scheduling and placement.

The shared card and menu pass adds 45 matches across MISSEL and TITTLE.
Stagecoach’s `regionmap.function_offsets` locates candidates independently
of preceding functions, masking only the compiled ELF relocations.
The software and hardware event loops have the same instruction pattern.
Their event globals and the calls in the card loader distinguish them.
[Callback scheduling](cards.py) moves the first event load before stack
setup and saves each handle before preparing the next call. Other card
file operations still differ internally.

The comparison and controller initialization routines also match in
MISSEL and TITTLE. Moving the pointer increment into a load delay
reproduces the comparison loop. STOP shares the menu pan, texture,
playlist initialization, pause and stop routines. The CD control
table begins at 0x80080E94.

## Remaining differences

The search tried GCC 2.6.3 and 2.7.2 with different scheduling and
small-data options. The following changes need further source work.

* STOP's `initStopAudio` and `initStopObjects` occupy 196 and 200 bytes
  between verified call destinations. The US sizes are 200 and 228.
* TITTLE's `initMenuScreen` has 948 bytes before `initTitleSettings`
  at 0x80024AD8, against 964 in the US. The screen initializer and
  camera functions therefore cannot all use one address adjustment.
* MISSEL's `updateMapRoute` spans 1,680 bytes between the call targets
  0x8002FD88 and 0x80030418, against 1,488 in the US. The neighboring
  site and link routines also have distinct size changes.
