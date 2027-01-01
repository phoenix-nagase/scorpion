"""Compare STOP storage landmarks against regional executables with BSS headers.

Run after extracting all three releases. No image or disassembly is emitted.
"""
from pathlib import Path
import re
import struct
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "analysis"))
import psxexe
from regions import crt0

REGIONS = ("usa", "eur", "jpn")
CONTROLS = ("game", "gamevs", "loader", "missel", "movie", "tittle")
STOP = {
    # First address after the GP-relative Gs flags, inferred end of commons.
    "usa": (0x8008D000, 0x800970CC),
    "eur": (0x8008D024, 0x800970F0),
    "jpn": (None, 0x8008C010),
}


def symbols(program):
    path = ROOT / "config" / "usa" / f"symbol_addrs.{program}.txt"
    return {name: int(addr, 16) for name, addr in
            re.findall(r"^(\w+)\s*=\s*(0x[\da-fA-F]+);", path.read_text(), re.M)}


def read(region, program):
    exe = (ROOT / "disc" / region / f"{program}.exe").read_bytes()
    return psxexe.parse(exe), exe[psxexe.HEADER_SIZE:]


def require(condition, message):
    if not condition:
        raise ValueError(message)


def find_unique(data, pattern):
    at = data.find(pattern)
    require(at >= 0 and at % 4 == 0 and data.find(pattern, at + 1) < 0,
            "missing or ambiguous code landmark")
    return at


def sign16(word):
    return ((word & 0xFFFF) ^ 0x8000) - 0x8000


def absolute(data, offset, op):
    upper, lower = struct.unpack_from("<II", data, offset)
    require(upper >> 26 == 15 and lower >> 26 == op and
            ((upper >> 16) & 31) == ((lower >> 21) & 31), "unexpected address pair")
    return ((upper & 0xFFFF) << 16) + sign16(lower)


def key_off_end(image, stores):
    # flushSoundVoices ends by copying six halfwords to the SPU. The two
    # pending key-off masks are loaded, then cleared before those stores.
    at = find_unique(image, stores)
    loads = [absolute(image, at + i, 37) for i in (-80, -72)]
    clears = [absolute(image, at + i, 41) for i in (-32, -24)]
    require(loads == clears and loads[0] + 4 == loads[1], "key-off pair mismatch")
    return loads[1] + 4


def after_flags(image, header, extract_flags):
    # The Gs node sorter extracts the subdivision bits before storing them.
    at = find_unique(image, extract_flags) + len(extract_flags)
    store, = struct.unpack_from("<I", image, at)
    if store >> 26 == 15:
        # Japanese builds place this field elsewhere, outside GP-relative data.
        absolute(image, at, 43)
        return None
    require(store >> 26 == 43 and ((store >> 21) & 31) == 28, "expected GP store")
    gp, _, _ = crt0(struct.unpack(f"<{len(image)//4}I", image),
                     header["text_addr"], header["pc"])
    require(gp is not None, "missing startup GP")
    return gp + sign16(store) + 4


def main():
    header, image = read("usa", "stop")
    pins = symbols("stop")
    voice = pins["flushSoundVoices"] - header["text_addr"]
    sorter = pins["gsSortNodeBatch"] - header["text_addr"]
    stores = image[voice + 0x2DC:voice + 0x2F4]
    extract_flags = image[sorter + 0x90:sorter + 0xA0]
    frame = pins["runStopFrame"] - header["text_addr"]
    init = pins["initStopImage"] - header["text_addr"]
    for region in REGIONS:
        for program in (*CONTROLS, "stop"):
            label = f"{region}/{program}"
            h, data = read(region, program)
            end = key_off_end(data, stores)
            if region == "usa":
                names = symbols(program)
                require(names["gKeyOffLow"] == end - 8 and names["gKeyOffHigh"] == end - 4,
                        f"{label} key-off symbols disagree")
            if program in ("tittle", "stop"):
                start = after_flags(data, h, extract_flags)
                if region == "usa":
                    require(start == names["gGsSubdivision"] + 4, f"{label} Gs layout")
            if program != "stop":
                require(end == h["bss_addr"] + h["bss_size"], f"{label} end")
                if program == "tittle":
                    expected = None if region == "jpn" else h["bss_addr"]
                    require(start == expected, f"{label} Gs layout")
                continue
            require(h["bss_addr"] == h["bss_size"] == 0, f"{label} unexpected BSS")
            require((start, end) == STOP[region], f"{label} changed storage landmarks")
            # The active buffer stride is 4,000 bytes. The next object,
            # assigned to the image script, independently bounds both copies.
            stride = find_unique(data, image[frame + 0x1C:frame + 0x30])
            init_at = find_unique(data, image[init:init + 0x30])
            packets = absolute(data, stride + 20, 9)
            part = absolute(data, init_at + (0x4C if region == "jpn" else 0x60), 9)
            require(part == packets + 2 * 4000, f"{label} packet storage extent")
            if region == "usa":
                require((packets, part) == (pins["gStopPackets"], pins["gStopImage"]),
                        "US packet symbols disagree")
            print(f"{label}: packet buffers {packets:#010x} to {part:#010x} exclusive")
            first = "unknown" if start is None else f"{start:#010x}"
            print(f"{label}: inferred start {first}, end {end:#010x} exclusive")
    print("18 key-off controls and 3 TITTLE layouts checked")


if __name__ == "__main__":
    main()
