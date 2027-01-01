# European rebuild

After extracting the US and European data tracks and running the US
split, run `make verify-eur`. Both European pressings contain identical
copies of all nine executables. This target compares each file with
the extracted European copy, including the regenerated PS-X EXE header.

* [SCES_000.07](launcher/README.md) starts the game and displays the
  PAL artwork. Its output is `build/reg-launcher/SCES_000.07`.
* `build/eur/X/PSX.EXE` uses the US dispatcher with the European header.
* The other seven programs in `build/eur/X/` preserve US input order.
  [The linker driver](build.py) compiles changed units with REGION_EUR
  and reuses verified US objects for shared code and reviewed assembly.
  The first instruction stays put. Everything after the code, including
  the global pointer and cleared storage, moves by the change in code
  length. The link reconstructs the entire instruction range. The disc
  supplies data on either side except for the two recovered STOP tables.
  The separate ELF files are for inspecting code and relocations only.

| Program | Linked text bytes including alignment | Change from US |
| --- | ---: | ---: |
| LOADER | 134,688 | −100 |
| MOVIE | 87,788 | −12 |
| GAME | 378,404 | +52 |
| GAMEVS | 286,632 | +32 |
| STOP | 131,696 | +36 |
| MISSEL | 295,760 | −36 |
| TITTLE | 195,588 | −84 |

The PAL builds establish that the halfword eight bytes into the US
display environment in GAME and GAMEVS is the horizontal screen origin.
The next field holds the PAL vertical offset of 24 lines. GAME also
uses later counter thresholds in mission, pause and transition frames.
The HUD derives tape scales at runtime. The stores to independent globals
let the compiler delay saving the stack frame until the second scale load.

LOADER uses a 400-point bonus threshold in place of 460. MOVIE derives
duration from sectors without the US 45-frame subtraction. See the
[menu notes](menus/README.md) for display and save format changes.
