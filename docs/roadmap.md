# US work after code matching

All eight programs rebuild exactly. The linked code count includes
[reviewed assembly](build.md#runtime-and-graphics-assembly). It does
not measure how much of the data layout or game behavior we understand.

## 1. Establish storage boundaries

The non-asset report credits 60,831 of 2,282,479 bytes (2.67%).
The 1,167,788 bytes of reviewed embedded assets are tracked separately.

| Program | Unmatched BSS including small BSS | Unmatched initialized data including read-only data | Unnamed C entries | Unnamed assembly entries | Unnamed data addresses |
| --- | ---: | ---: | ---: | ---: | ---: |
| Main | 19,092 | 11,680 | 1 | 0 | 6 |
| LOADER | 58,124 | 30,764 | 2 | 0 | 154 |
| MOVIE | 425,932 | 79,636 | 0 | 0 | 61 |
| GAME | 446,748 | 39,560 | 8 | 8 | 583 |
| GAMEVS | 477,576 | 32,524 | 9 | 8 | 475 |
| STOP | Unknown | 29,832 | 1 | 3 | 15 |
| MISSEL | 276,112 | 113,560 | 67 | 9 | 629 |
| TITTLE | 144,168 | 36,340 | 4 | 0 | 296 |
| **Total tracked** | **1,847,752** | **373,896** | **92** | **28** | **2,219** |

Confirm STOP's clearing range first. Its missing BSS could change the
denominator. Trace MOVIE's input, output and ring buffers from setup
through playback. Compare GAME and GAMEVS object pools and render
buffers. Check start addresses, sizes, alignment and lifetime against
all users before giving each object a C definition. The executable
comparison alone cannot establish the boundaries of zero-filled objects.

## 2. Recover initialized tables and names

Start with MISSEL's menu and mission tables. Match references to the
67 anonymous C entries before assigning names. Review the four
anonymous BIOS selectors against other programs and name the 24
subdivision entries consistently with their recursive routines.
Split the 348,844 writable and 25,052 read-only bytes by ownership.
Keep the [asset inventory](../config/usa/assets.tsv) synchronized with
any moved split boundaries.

Naming counts measure linked copies. The current report has 5,536
named code entries out of 5,656. Stagecoach finds names for 4,521 of
6,740 data addresses. An address with a name can still have an
unconfirmed type or several aliases.

## 3. Improve types and verify behavior

The source scan flags 2,556 raw offset accesses across program builds,
including 998 in GAME, 748 in GAMEVS and 605 in MISSEL. Use the paired
flight routines to confirm structure fields. Review the 33 prototype
annotations and callback signatures before removing register or stack
constraints. The 5,078 steering annotations include intentional SDK
instruction choices. Treat them as review leads, not defects.

Run the host tests and compare the linked images after each batch.
Exercise mission transitions, versus play, controller changes during
movie playback and save/load on a console or emulator. Record the
observed behavior before changing uncertain names or layouts.

## Reproduce

Run `make split`, then `make report`. The README and tracker use linked
object ownership and reviewed assembly. The separate `make progress`
source scan supplies the data naming and raw offset counts. It can miss
macro-generated functions. Use `build/SLUS_000.01.json` for the
asset-separated section totals and `scripts/twins_report.py` to compare
programs. Counts above describe the first complete US code report.
