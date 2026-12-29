"""Expose the disc's standalone X/ programs to Stagecoach."""
from hashlib import sha1
from pathlib import Path

import project
import psxexe


def extract(region_dir):
    root = Path(region_dir)
    programs = {}
    for path in project.load().disc_files:
        name = Path(path).stem.lower()
        exe = (root / path).read_bytes()
        header = psxexe.parse(exe)
        image = exe[psxexe.HEADER_SIZE:]
        if len(image) != header["text_size"]:
            raise ValueError(f"{path}: unexpected executable size")
        (root / f"{name}.exe").write_bytes(exe)
        (root / f"{name}.text").write_bytes(image)
        programs[name] = {"size": len(exe), "sha1": sha1(exe).hexdigest(), **header}
    return programs
