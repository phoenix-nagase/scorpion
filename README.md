# Scorpion

Matching decompilation of Air Combat for PlayStation. The US build targets
the AIRCOMBAT disc dated 1995-08-22. The boot executable has SHA-1
`e6c1e38c9fc56e7bec42f0d2f7e2dcef04adfbd9`.

## Status

[![code](https://api.decmp.dev/badge/phoenix-nagase/scorpion.svg?label=code&measure=matched_code_percent&version=SLUS_000.01)](https://decmp.dev/phoenix-nagase/scorpion?version=SLUS_000.01)
[![non-asset data](https://api.decmp.dev/badge/phoenix-nagase/scorpion.svg?label=non-asset%20data&category=nonasset&measure=matched_data_percent&version=SLUS_000.01)](https://decmp.dev/phoenix-nagase/scorpion?version=SLUS_000.01&category=nonasset)

Each check covers the loadable image and the complete executable with its
regenerated PS-X EXE header. Matched code includes 1,530,332 bytes from
C units and 3,472 bytes of [reviewed assembly](docs/build.md#runtime-and-graphics-assembly).
The original disc supplies the assembly locally. Alignment words are
outside the function count. Shared routines count once per linked copy.
See the [remaining work](docs/roadmap.md) for data and naming priorities.

| Program | Disc file | Exact | Matched | Named |
| --- | --- | --- | --- | --- |
| main | `SLUS_000.01` | ✅ | 123 / 123 functions, 24,428 / 24,428 bytes | 123 / 123 functions |
| loader | `X/LOADER.EXE` | ✅ | 589 / 589 functions, 134,648 / 134,648 bytes | 589 / 589 functions |
| movie | `X/MOVIE.EXE` | ✅ | 384 / 384 functions, 87,704 / 87,704 bytes | 384 / 384 functions |
| game | `X/GAME.EXE` | ✅ | 1,106 / 1,106 functions, 378,144 / 378,144 bytes | 1,106 / 1,106 functions |
| gamevs | `X/GAMEVS.EXE` | ✅ | 931 / 931 functions, 286,392 / 286,392 bytes | 931 / 931 functions |
| stop | `X/STOP.EXE` | ✅ | 636 / 636 functions, 131,524 / 131,524 bytes | 636 / 636 functions |
| missel | `X/MISSEL.EXE` | ✅ | 1,078 / 1,078 functions, 295,504 / 295,504 bytes | 1,078 / 1,078 functions |
| tittle | `X/TITTLE.EXE` | ✅ | 809 / 809 functions, 195,460 / 195,460 bytes | 809 / 809 functions |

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

## Regional builds and emulator checks

All nine [European executables](regional/eur/README.md) and the
[Japanese boot executable](regional/jpn/main/README.md) rebuild exactly.
The [Japanese secondary programs](regional/jpn/README.md) have 4,758 verified functions.
See [regional checks](docs/roadmap.md#regional-checks) for commands.
The public progress report measures the US build only. Run
`make test-redux` after building to check that PCSX-Redux reaches the
US boot program's C entry.
