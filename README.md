# Scorpion

Matching decompilation of Air Combat for PlayStation. The US build targets
the AIRCOMBAT disc dated 1995-08-22. The boot executable has SHA-1
`e6c1e38c9fc56e7bec42f0d2f7e2dcef04adfbd9`.

## Status

[![code](https://api.decmp.dev/badge/phoenix-nagase/scorpion.svg?label=code&measure=matched_code_percent&version=SLUS_000.01)](https://decmp.dev/phoenix-nagase/scorpion?version=SLUS_000.01)
[![non-asset data](https://api.decmp.dev/badge/phoenix-nagase/scorpion.svg?label=non-asset%20data&category=nonasset&measure=matched_data_percent&version=SLUS_000.01)](https://decmp.dev/phoenix-nagase/scorpion?version=SLUS_000.01&category=nonasset)

Each check covers the loadable image and the complete executable with its
regenerated PS-X EXE header. Unconverted code builds from locally generated
assembly. Counts include each copy of shared routines and may change as
function boundaries are refined.

| Program | Disc file | Exact | In C | Named |
| --- | --- | --- | --- | --- |
| main | `SLUS_000.01` | ✅ | 101 / 123 functions, 20,836 / 24,428 bytes | 120 / 123 functions |
| loader | `X/LOADER.EXE` | ✅ | 293 / 588 functions, 56,128 / 134,652 bytes | 332 / 588 functions |
| movie | `X/MOVIE.EXE` | ✅ | 262 / 382 functions, 45,188 / 87,712 bytes | 294 / 382 functions |
| game | `X/GAME.EXE` | ✅ | 333 / 1,104 functions, 57,380 / 378,152 bytes | 371 / 1,104 functions |
| gamevs | `X/GAMEVS.EXE` | ✅ | 317 / 929 functions, 53,140 / 286,400 bytes | 352 / 929 functions |
| stop | `X/STOP.EXE` | ✅ | 254 / 633 functions, 43,828 / 131,536 bytes | 288 / 633 functions |
| missel | `X/MISSEL.EXE` | ✅ | 368 / 1,076 functions, 62,444 / 295,512 bytes | 410 / 1,076 functions |
| tittle | `X/TITTLE.EXE` | ✅ | 312 / 806 functions, 53,720 / 195,472 bytes | 354 / 806 functions |

Run `make report` to verify all eight programs and refresh both this table
and [the US progress report](progress/SLUS_000.01.json). Commit both updates
with the matching changes. Each push to `main` publishes the report to
[decmp.dev](https://decmp.dev/phoenix-nagase/scorpion?version=SLUS_000.01) and saves a
`SLUS_000.01_report` artifact for ByteMatch. CI uses the checked-in report
because it has no disc image. The data badge
counts variables, tables and cleared storage. It excludes the embedded
graphics, audio and display text listed in the [asset inventory](config/usa/assets.tsv).

The checked-in report retains every byte. Both `make report` and CI use
`scripts/tracker.py` to split the reviewed ranges into a separate
[assets category](https://decmp.dev/phoenix-nagase/scorpion?version=SLUS_000.01&category=assets).
The inventory uses hexadecimal offsets from the start of each load image,
excluding the executable header, with exclusive end offsets. Update it
when splitting a listed unit or identifying another embedded asset.
Unclassified bytes stay in the non-asset count.

## Rebuild

Use Python 3.12, GNU Make, clang and GNU binutils with the
`mipsel-linux-gnu-` prefix. From the repository root on macOS, run

```sh
git submodule update --init --recursive
python3.12 -m venv .venv
.venv/bin/python -m pip install -r requirements.txt
source .venv/bin/activate
bash tools/get_toolchain.sh
make setup DISC="/path/to/Air Combat (USA) (Track 01).bin"
make split
make verify
make progress
```

Supply your own data track. The build needs no audio tracks. Keep disc
files under the ignored `disc/` directory. Run `make split` again after
changing segment boundaries or symbols, then run `make verify` separately.

## Matching notes

The entry point at 0x800139B0 clears 0x8001BDDC–0x80022474 (exclusive)
and sets gp to 0x8001BDC0. All 16 functions between startup and the
first BIOS stub now match in C. The [boot walkthrough](docs/boot.md)
traces the program selection, disc queue and handoff to the next executable.
The dispatcher and its helpers use GCC 2.6.3 at -O0 with -G0 or -G4 and ASPSX 2.21 mode.

All seven secondary programs load at 0x80023000. Select one explicitly
with `-p` when testing a candidate. For example, the palette lookup
routine matches in each program at -O2 with GCC 2.6.3.

```sh
.venv/bin/python tools/trycc.py -p game src/shared/clut.c 0x800566B8 24
```

See [build notes](docs/build.md) for memory layout and [program notes](docs/systems.md)
for gameplay, save data, menu and movie routines.

The [twins report](docs/twins.md) compares all 28 pairs of programs.
LOADER shares 104 strict function matches with the boot executable.
See [Stagecoach's matching guide](tools/docs/agents.md).

The build files and headers are adapted from Stagecoach's stand-in
project under the [MIT license](STAGECOACH-LICENSE).
