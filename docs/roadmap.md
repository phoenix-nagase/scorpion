# US work after code matching

All eight programs rebuild exactly. The linked count includes
[reviewed assembly](build.md#runtime-and-graphics-assembly). It measures
binary matching separately from data recovery and behavior testing.

## Phase 12 · Code names

All 5,656 linked entries now have descriptive names. The last pass
named 92 C entries and 28 assembly entries, including the two sets of
flight controls and 24 alternate subdivision entries. These names are
inferred from behavior and callers. In particular, `loaderReturnOne`
and `versusReturnZero` describe the return values. Their purpose is
still unknown.

## Phase 13 · Storage and data

The non-asset report credits 1,135,075 of 2,281,955 bytes (49.74%).
The 1,168,312 bytes of reviewed embedded assets are tracked separately.
[The recovered buffers](build.md#checking-recovered-storage) account
for 1,073,924 bytes. The MOVIE mixer, position and controller data
account for another 80 bytes. The [STOP tables](../regional/stop/README.md)
recover 240 bytes of pointers and script records. The 524 bytes of
scrolling text they reference count as assets.

| Program | Unmatched BSS including small BSS | Unmatched initialized data including read-only data | Unnamed data addresses |
| --- | ---: | ---: | ---: |
| Main | 19,092 | 11,680 | 6 |
| LOADER | 58,124 | 30,764 | 154 |
| MOVIE | 9,640 | 79,556 | 47 |
| GAME | 184,604 | 39,560 | 580 |
| GAMEVS | 182,664 | 32,524 | 472 |
| STOP | Unknown | 29,068 | 12 |
| MISSEL | 210,576 | 113,560 | 629 |
| TITTLE | 109,128 | 36,340 | 296 |
| **Tracked total** | **773,828** | **373,052** | **2,196** |

Start with MISSEL's menu tables and object pools. Compare the paired
GAME and GAMEVS object layouts next. The remaining initialized bytes
include 348,524 writable and 24,528 read-only bytes. Keep the
[asset inventory](../config/usa/assets.tsv) synchronized with split
boundaries. Stagecoach finds names for 4,527 of 6,723 linked data
addresses, including shared copies.

STOP's BSS extent is parked. All three regions have a zero length
in the STOP header. The US boot dispatcher copies the header fields
before replacing the stack settings. Known globals extend past the
loaded image, but the last known access cannot establish the full
allocation. The data denominator may change with new evidence.

## Phase 14 · Types and readability

MOVIE uses the same 16-byte file record as the boot program and a
shared display structure across decoding and playback. GAMEVS now
sets ordering table depth and tag pointers through named fields.
The source scan flags 2,572 raw offset expressions across program builds.
Prioritize GAME (1,008), GAMEVS (752) and MISSEL (606). Review callback
signatures and the 34 prototype annotations before removing register or
stack constraints. The 5,091 steering annotations include intentional
SDK instruction choices.

## Phase 15 · Validation and regional assessment

Run `make test-gameplay` for synthetic host checks. The MOVIE test covers
buffer alternation, slice uploads, centering, frame limits and signature
failure with mocked hardware. Run `make test-redux` to load the rebuilt US
boot executable in PCSX-Redux and stop at `main` (0x80013B04). See the
[emulator guide](../tools/docs/console-traces.md) for discovery and setup.
Full gameplay validation remains open. Exercise mission transitions, versus play,
controller changes during movie playback and save/load with a separate
test memory card.

The two European dumps (standard and EDC) contain identical copies of
all nine executables. Their boot file is `SCES_000.07`. The additional
`X/PSX.EXE` has the same loadable image as the US boot program.
The check below regenerates its European header. Japan starts from
`PSX.EXE` and has seven secondary programs. Its boot entry is
`0x800139CC`. The Japanese secondary programs are still in progress.

Run `make split`, then `make report` for US verification. Use
`build/SLUS_000.01.json` for asset-separated section totals and
`scripts/twins_report.py` to compare programs. The separate
`make progress` source scan supplies data naming and raw offset counts.
It can miss macro-generated functions.

### Regional checks

Start from a verified US build. Extract each data track separately.
Stagecoach recognizes the Japanese root `PSX.EXE` without a
`SYSTEM.CNF`. The two European dumps share the same extraction directory.

```sh
.venv/bin/python tools/extract.py "/path/to/European data track.bin"
.venv/bin/python tools/extract.py "/path/to/Japanese data track.bin"
bash tools/get_toolchain.sh 2.7.2-psx
make verify-eur
make verify-jpn
.venv/bin/python tools/analysis/regions.py ident
.venv/bin/python tools/analysis/regions.py funcs -r jpn -p main --top 10
```

* Europe matches [all nine executables](../regional/eur/README.md)
  on both the standard and EDC discs. PCSX-Redux reached 0x80023770
  in the rebuilt launcher. The individual `verify-eur-launcher` target
  checks only the launcher-specific C and header.
* Japan rebuilds the entire [boot program](../regional/jpn/main/README.md)
  byte-for-byte, including the regenerated header. The 110 C routines
  account for 24,008 bytes. Startup, system calls and alignment account
  for another 428 bytes. `make verify-jpn-frame` remains available for
  checking just the three frame routines with the US compiler.
  The [secondary inventory](../regional/jpn/README.md) tracks 5,204
  verified functions and 414 open US references across seven programs.

For disc boot checks, use a local data track with
`.venv/bin/python tools/redux.py --disc IMAGE --until ADDRESS --timeout 75`.
The US disc reached 0x80013B04 and the MOVIE entry address
0x800245B8. Europe reached 0x800234D4 and
0x800139B0, and Japan reached 0x800139CC and 0x80013A88.
These checks exercise the original discs. The rebuilt Japanese boot program also reached
0x80013B14 with `tools/redux.py build/reg-jmain/PSX.EXE --until 0x80013B14`. All three STOP headers leave the BSS
size at zero, so the allocation boundary remains open.

The release summary in `make progress` counts declared regional
variants. No complete regional source lists have been declared yet.
A zero there does not imply that every function matches. Use the
verification targets above for current regional coverage.
