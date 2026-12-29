# Scorpion

Matching decompilation of Air Combat for PlayStation. The US build targets
the AIRCOMBAT disc dated 1995-08-22. The boot executable has SHA-1
`e6c1e38c9fc56e7bec42f0d2f7e2dcef04adfbd9`.

## Status

Each check covers the loadable image and the complete executable with its
regenerated PS-X EXE header. Unconverted code builds from locally generated
assembly. Counts include each copy of shared routines and may change as
function boundaries are refined.

| Program | Disc file | Exact | In C | Named |
| --- | --- | --- | --- | --- |
| main | `SLUS_000.01` | ✅ | 16 / 122 functions, 4,564 / 24,432 bytes | 35 / 122 functions |
| loader | `X/LOADER.EXE` | ✅ | 1 / 586 functions, 24 / 134,660 bytes | 3 / 586 functions |
| movie | `X/MOVIE.EXE` | ✅ | 1 / 381 functions, 24 / 87,716 bytes | 3 / 381 functions |
| game | `X/GAME.EXE` | ✅ | 1 / 1,103 functions, 24 / 378,156 bytes | 3 / 1,103 functions |
| gamevs | `X/GAMEVS.EXE` | ✅ | 1 / 928 functions, 24 / 286,404 bytes | 3 / 928 functions |
| stop | `X/STOP.EXE` | ✅ | 1 / 632 functions, 24 / 131,540 bytes | 3 / 632 functions |
| missel | `X/MISSEL.EXE` | ✅ | 1 / 1,075 functions, 24 / 295,516 bytes | 3 / 1,075 functions |
| tittle | `X/TITTLE.EXE` | ✅ | 1 / 805 functions, 24 / 195,476 bytes | 3 / 805 functions |


After verifying a build, refresh this table with
`.venv/bin/python tools/progress.py usa --readme`.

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
The boot C units use GCC 2.6.3 at -O0 with -G0 or -G4 and ASPSX 2.21 mode.

All seven secondary programs load at 0x80023000. Select one explicitly
with `-p` when testing a candidate. For example, the palette lookup
routine matches in each program at -O2 with GCC 2.6.3.

```sh
.venv/bin/python tools/trycc.py -p game src/game/clut.c 0x800566B8 24
```

See [build notes](docs/build.md) for memory layout and open questions.

The [twins report](docs/twins.md) compares all 28 pairs of programs.
LOADER shares 103 strict function matches with the boot executable.
See [Stagecoach's matching guide](tools/docs/agents.md).

The build files and headers are adapted from Stagecoach's stand-in
project under the [MIT license](STAGECOACH-LICENSE).
