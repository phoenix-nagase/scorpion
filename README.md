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
function boundaries are refined. See the [remaining assembly](docs/build.md#runtime-and-graphics-assembly)
for a breakdown.

| Program | Disc file | Exact | In C | Named |
| --- | --- | --- | --- | --- |
| main | `SLUS_000.01` | ✅ | 105 / 123 functions, 24,028 / 24,428 bytes | 122 / 123 functions |
| loader | `X/LOADER.EXE` | ✅ | 558 / 592 functions, 134,264 / 134,660 bytes | 587 / 592 functions |
| movie | `X/MOVIE.EXE` | ✅ | 360 / 385 functions, 87,404 / 87,708 bytes | 384 / 385 functions |
| game | `X/GAME.EXE` | ✅ | 1,071 / 1,121 functions, 377,744 / 378,204 bytes | 1,090 / 1,121 functions |
| gamevs | `X/GAMEVS.EXE` | ✅ | 896 / 946 functions, 285,992 / 286,452 bytes | 914 / 946 functions |
| stop | `X/STOP.EXE` | ✅ | 607 / 640 functions, 131,164 / 131,540 bytes | 632 / 640 functions |
| missel | `X/MISSEL.EXE` | ✅ | 1,023 / 1,094 functions, 294,864 / 295,568 bytes | 1,002 / 1,094 functions |
| tittle | `X/TITTLE.EXE` | ✅ | 761 / 813 functions, 194,872 / 195,476 bytes | 805 / 813 functions |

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
