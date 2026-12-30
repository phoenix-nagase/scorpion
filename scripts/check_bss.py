"""Check linked storage addresses that are invisible to the image comparison."""
from pathlib import Path
import re
import subprocess
import sys

# Include the next known symbol after each recovered group to catch a
# change in its trailing size even when no code refers to the last byte.
BOUNDARIES = {
    "movie": ("gMovieInputBuffer0", "gMovieInputBuffer1", "gMovieOutputBuffer",
              "gMovieRingBuffer", "gMovieDisplay", "gClearPacket"),
    "game": ("gFlightPackets", "gSelectedWingman"),
    "gamevs": ("gVersusTags", "gPreviousButtons", "gVersusPacketsA",
               "gVersusPacketsB", "gStreamPayload"),
    "missel": ("gSelectionTagsA", "gSelectionTagsB", "gProgramLimit"),
    "tittle": ("gTitleCharBitmap", "gTitlePan", "gTitlePackets", "gMenuLevel"),
}


def check(program, config, listing):
    pins = {name: int(value, 16) for name, value in
            re.findall(r"^(\w+) = 0x([\da-fA-F]+);", config, re.M)}
    linked = {name: int(value, 16) for value, name in
              re.findall(r"^([\da-fA-F]+) [Bb] (\w+)$", listing, re.M)}
    checked = set(pins).intersection(linked)
    missing = set(BOUNDARIES.get(program, ())) - checked
    if missing:
        raise ValueError(f"{program}: missing BSS boundaries {sorted(missing)}")
    for name in sorted(checked):
        if linked[name] != pins[name]:
            raise ValueError(f"{program}: {name} expected {pins[name]:#x}, got {linked[name]:#x}")
    return len(checked)


if __name__ == "__main__":
    nm, region, *programs = sys.argv[1:]
    count = 0
    for program in programs:
        suffix = "" if program == "main" else "." + program
        config = Path("config", region, f"symbol_addrs{suffix}.txt").read_text()
        listing = subprocess.check_output([nm, Path("build", region, program + ".elf")], text=True)
        count += check(program, config, listing)
    print(f"Checked {count:,} linked BSS addresses")
