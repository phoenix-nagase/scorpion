# European launcher

Run `.venv/bin/python regional/eur/launcher/verify.py` from the repository
root after extracting the European disc and installing the toolchain.
The check builds and links 22 functions, compares the exact code ranges
and the five-way switch table against SCES_000.07, and checks its rebuilt
header. Generated files stay in the ignored build directory.

The constructor hook starts at 0x800234CC. Startup at 0x800234D4 clears
0x800320EC through 0x8003377B, including the small globals before the
header's BSS start at 0x80032144. Launcher C spans 0x80023590 up to the
first SDK stub at 0x800249AC. It selects PAL video, unpacks the embedded
TIM at 0x8002AF40, queues three sprites, then hands off to X/PSX.EXE.
The alternate chunked decoder preserves partial back-references across
calls. Startup assembly, the subsequent SDK and BIOS routines, and artwork
are outside this check. No complete launcher executable is produced.
