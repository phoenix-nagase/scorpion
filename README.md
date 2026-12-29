# Scorpion

Matching decompilation of Air Combat for PlayStation. The first target is
the US boot executable `SLUS_000.01` from the AIRCOMBAT disc dated 1995-08-22.
Its SHA-1 is `e6c1e38c9fc56e7bec42f0d2f7e2dcef04adfbd9`.
The seven executables under `X/` are outside this initial build.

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
and sets gp to 0x8001BDC0. The first three functions after startup
match with GCC 2.6.3, -O0, -G0 and maspsx in ASPSX 2.34 mode.
These settings are provisional for the remaining code. Names in
`src/frame.c` are inferred from the loop at 0x80013D08.

The next function is main at 0x80013B04. Split it from the start of
the boot assembly segment in `config/usa/main.yaml` to work on it.
See [Stagecoach's matching guide](tools/docs/agents.md).

The build files and headers are adapted from Stagecoach's stand-in
project under the [MIT license](STAGECOACH-LICENSE).
