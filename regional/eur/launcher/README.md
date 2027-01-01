# European launcher

Use an extracted European disc and a verified US build. From the repository
root, generate the regional symbol map, then link the complete launcher.

```sh
.venv/bin/python regional/secondary.py eur loader --launcher
.venv/bin/python regional/eur/launcher/build.py
```

The output `build/reg-launcher/SCES_000.07` matches all 65,536 bytes of
the original file, including the regenerated header. The launcher selects
PAL video, unpacks a TIM at 0x8002AF40, queues three sprites, then hands
off to X/PSX.EXE. An alternate decoder preserves partial back-references
across calls.

The build links 201 C functions covering 30,900 bytes. These include the
constructor hook at 0x800234CC, the code from 0x80023590 to the first
BIOS stub at 0x800249AC, and 179 shared SDK functions. The US loader's
`gte_init.c` matches 104 bytes at 0x800297BC despite a difference in the
surrounding math library layout. The full link enforces section lengths,
placement and padding. C also supplies the five-entry switch table and
the 4,196-byte interrupt state at 0x80030FA0.

The disc supplies these reviewed assembly ranges, totaling 372 bytes.

* Startup at 0x800234D4 clears 0x800320EC through 0x8003377B, including
  small globals before the header's BSS start at 0x80032144. The four
  stack constants at 0x80023580 are data.
* Fourteen BIOS stubs each jump through a BIOS vector with a service
  number in the delay slot. The block at 0x8002A800 through 0x8002A87F
  contains six of these and the two critical-section syscall wrappers.
  The linker supplies the alignment word after each vector and the
  additional alignment word at 0x80029F18.

Remaining data including artwork comes from the local disc. For a quick
check of just the 22 launcher C functions, switch table and header, use
`.venv/bin/python regional/eur/launcher/verify.py` without the SDK probe.
