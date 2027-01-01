# US executable layout

The boot program loads at `0x80012000`. The seven programs under `X/` all
load at `0x80023000`. Each needs its own symbols, linker script and ELF.
Use the disc spelling `TITTLE`. The program names in Stagecoach are lowercase.

## Memory ranges

The boot startup routine clears memory through `0x80022474` (exclusive).
Six other executables specify their cleared storage in their headers.
The following ends are exclusive.

| Program | Entry | Runtime gp | BSS start | BSS end |
| --- | --- | --- | --- | --- |
| main | 0x800139B0 | 0x8001BDC0 | 0x8001BDDC | 0x80022474 |
| loader | 0x80024030 | 0x8005F274 | 0x8005F3D0 | 0x8006F2DC |
| movie | 0x800245B8 | 0x8004D12C | 0x8004D1B8 | 0x800B5184 |
| game | 0x80056420 | 0x8008CD4C | 0x8008CF2C | 0x800FA048 |
| gamevs | 0x8003F814 | 0x800725CC | 0x80072894 | 0x800E7188 |
| stop | 0x800272F8 | 0x8008CF1C | Unknown | Unknown |
| missel | 0x80025BFC | 0x80089850 | 0x80089ED4 | 0x800CD564 |
| tittle | 0x80035858 | 0x80122CC8 | 0x80122F24 | 0x8014624C |

Splat adds `bss_size` to the padded image end. This differs from the
header's BSS length when the clear range overlaps sector padding. For
GAMEVS the linked NOLOAD section includes a 0x94-byte gap before the
header's clear range. STOP supplies zero for both fields. Its project
end currently marks the padded image end. Check the loader and memory
references before assigning any further storage to STOP.

## Tooling notes

- Stagecoach's extraction hook normalizes the standalone disc files into
  the lower-case image and executable pairs that its verifier expects.
  Both verification targets pass `--require-all` so a missing extraction
  fails the build even if the manifest omits the program.
- The secondary executable wrapper reads `entry`, `bss` and `end` from
  `stagecoach.toml` and passes the header fields to Stagecoach's `mkexe.py`.
  The BSS size is the difference between the configured end and start.
  STOP omits both BSS options to preserve its zero fields.
- Splat decodes some division overflow guards as `tge`. GNU as rejects
  those under R3000. Only the generated assembly for secondary programs
  uses MIPS II mode. C and boot assembly retain the R3000 target.
- Stagecoach parses per-unit compiler flags from Makefile object lists.
  Keep the `O1_OBJECTS` and `O2_OBJECTS` variables so `trycc.py` sees the
  same optimization setting as Make.

## Compiler work to revisit

The initial frame routines match at -O0 and the seven copies of GetClut
match at -O2. These small samples cannot distinguish all compiler
versions or small-data thresholds. Test longer functions with control
flow, calls and global references before selecting defaults.

- GAME, GAMEVS and STOP have many filled call delay slots and no observed
  gp-relative loads or stores before their entry stubs. Try -O2 -G0 first
  in those ranges.
- MISSEL and TITTLE have optimized code with gp-relative accesses.
  Try -O2 -G8, then check global sizes and placement against the link.
- LOADER and MOVIE also use gp-relative addressing. Separate application
  code from shared library code before inferring flags for each unit.
- Refine the rodata, data and small-data boundaries as symbols are
  identified. The current coarse splits establish reproducible builds.

## Boot compiler and linker notes

The sixteen routines from `0x80013A6C` to `0x80014C40` match at -O0.
The dispatcher and queue own small globals and use -G4. The file index,
sort and frame units use -G0. ASPSX 2.21 mode reproduces the address
expansion in main that differed with 2.34. The seven GetClut copies
also match in 2.21 mode. These are verified build settings, though
other compiler and assembler versions may also match.

### Boot matching notes

- `ungpopt.py` assumes deferred function bodies. GCC 2.6.3 at -O0 leaves
  them in place and can emit a trailing common. The Makefile skips
  the reordering pass at -O0 to avoid rejecting this output.
- The linked `.sbss` input section of `disc_queue.c.o` starts at
  `0x8001BDE0`, just after the startup code's saved return address.
  Confirm this address in `build/usa/main.map` after any layout change.
  The build exports `gReadUnknown` so probes can resolve it from the ELF.
- Splat merged a BIOS stub with the next routine. Pinning the function
  at `0x80014C90` separates the two. Recompute twins after boundary edits.

```sh
.venv/bin/python tools/trycc.py -p main src/disc_queue.c 0x80014060 0x8E8
```

### Probing while the split changes

Stagecoach `trycc.py` reads global symbols from the linked ELF first.
The split symbol files supply missing names. A changed address can
therefore resolve to its previous value until the next link. When
working in parallel, keep candidate files separate and repeat any
disputed relocation check once the relevant program has linked.
Check the address in the updated map and run `make report` to verify
the complete images.

## Shared C units

The release's explicit source lists in `stagecoach.toml` feed Make and
Stagecoach. Add the source path there and the matching segment to each
program's YAML. The path in the split is relative to `src/`. Keep basenames
unique within a program. A shared path compiles once. Each link supplies
its own addresses for functions and data.

The 21 CD routines in `src/shared/cd_*.c` cover 2,484 consecutive bytes
per executable at -O2 -G0. The conversions between sectors and BCD time
provide a common anchor for the nearby command and callback routines.
Several short wrappers look identical after relocation masking. Their
order, call destinations and the complete linked images establish the
correspondence. SDK names and prototypes are inferred from the binaries.

STOP has callback storage beyond its padded image. The symbol pins reflect
its observed accesses. The [regional checks](../regional/stop/README.md)
support an exclusive upper bound of 0x800970CC for address classification.
This raises strict GAME to STOP twins from 397 to 567. Keep the header's
zero BSS fields until runtime evidence establishes the cleared range.

### Shared callbacks and LOADER small data

Each program links 14 further functions for stream copying and limits,
callback dispatch, interrupt masks and clearing state. The three clear
loops compile identically. Their positions and callers distinguish them.

LOADER's dispatch unit uses -O2 -G4. The frame counter belongs at
0x8005F3CC, immediately before the BSS address in the executable header.
maspsx emits its common definition as a local symbol in .sbss. The
Makefile exports that one symbol with objcopy for the assembly callers.
Declaring it extern instead changes the addressing sequence and adds
eight bytes to the frame presentation routine. Check the counter's
address in the link map when changing the toolchain.

### Disc caches and interrupt storage

Boot and LOADER each use 64 file records of 24 bytes followed by 128
directory records of 44 bytes. In boot the first directory starts at
0x800205A8. The path table reader writes its one-based ID there and its
parent four bytes later. The search loop starts at the parent field.
The cache ends before the word at 0x80021BA8. The size annotations in
the symbol files keep references inside these arrays relative to their
bases. Export both common symbols for assembly callers as for the frame
counter. Using -fno-common here would move the zeroes to initialized data.

The interrupt reset clears 0x419 words per program. The C definitions
cover the state, handler table, flags and stack within this range.
The second halfword of the state is also read as the in-interrupt flag.
The overall cleared range in STOP still needs independent confirmation.

### Division and compiler probes

MISSEL vectors, the two-argument arctangent, stereo note helper and
view matrix, lighting and track metadata routines match at -O2 -G0
with ASPSX 2.09 and --expand-div.
The assembler needs -march=mips2 for the original division traps. Keep
this override local to these objects and leave the compiler target alone.
For the same settings in Stagecoach trycc, use
`--march mips2 --expand-div --aspsx-version 2.09`. For unsplit
routines, the direct gas probe uses project defaults.

### Flight compiler settings

Both controller readers, object release, Q12 multiplication, both drift
routines and GAMEVS flash and ordering match with -O1 -G0 and -fschedule-insns2. The Makefile applies the extra
pass to those objects only. Use `--cc1-flag=-fschedule-insns2` with trycc or asmdiff.
Plain -O1 can produce the same operations in a different order.

The empty assembly statements in object release and GAMEVS controls
preserve store order during scheduling. The shared Q12 multiply inserts
two explicit no-ops after `mflo` to reproduce the original padding.
These workarounds carry `FAKE(asm)` tags.

The CD wait functions use empty compiler barriers after acknowledging
the interrupt status. They keep the result copy out of an earlier branch
delay slot. The GPU byte fill and send loops retain a stack slot to match
their original frames.

### CD interrupt table and probes

Each program owns 20 bytes of read-only data generated by the switch
in `cdServiceInterrupt`. The table belongs to program data. The embedded
asset inventory is unchanged. For a standalone probe, give trycc the
table base for the selected program. The following resolves all 79
relocated words in boot.

```sh
.venv/bin/python tools/trycc.py -p main -O2 -G0 src/shared/cd_service.c 0x80015644 0x428 --section-base .rodata=0x80013668
```

The function count increased by two when separating BIOS stubs from
texture uploads in LOADER and MOVIE. Four bytes of alignment per stub
are now outside the code total. The per-object scheduling list in the
Makefile also covers the new GAME and GAMEVS mission and effect units.

### Return delay slots

For the GAME and GAMEVS objects listed in `EPILOGUE_UNITS`, Make runs
`scripts/epilogue.py` between cc1 and maspsx. This reproduces assembler
scheduling of a short stack restore into the return delay slot. At the
end of a direct global initializer, a store independent of the stack
can also fill the delay after the return address load. HUD initializers
may put an empty GCC register constraint after loading the base address.
The pass accepts the empty marker pair and rejects intervening instructions
inside the markers. Run
`python3 scripts/test_epilogue.py` for the accepted and excluded forms.
Stagecoach trycc does not apply this filter. Check the linked program
when a probe differs only at the return.

### Shared jump tails and frame setup

The two track fades and tempo adjustment use expanded division.
For these objects `scripts/tails.py` shares identical store-and-jump
sequences on adjacent paths. Two paths that mask the same argument
in the delay slot of a jump to the same label can share that jump.
The earlier path uses its final add in the new jump's delay slot.

For the object drop routines and several projectile helpers, `scripts/prologue.py` orders the
independent stack saves by descending offset. When a conditional
branch follows the saves, it places an argument
copy in the conditional branch delay slot. The branch reads the result
of a global load. Its source is independent of the copy.

These steps run on compiler output before maspsx. Run
`scripts/test_tails.py` and `scripts/test_prologue.py` with the project
Python, then verify the final linked programs. Standalone probes omit
both steps.

The voice attribute writer also uses expanded division. When a halfword
load precedes a jump to a register-only address addition, the jump can
execute the addition in its delay slot and continue at the store.
The register loaded must be independent of the addition. The fallthrough
path still executes the original addition.

### Shared small globals

Use a tentative definition for a small common in a unit that addresses
it through GP. The build and Stagecoach probes use `--use-comm-section`
with four-byte maximum alignment. The linker resolves the common at the
split data symbol. Keep an extern declaration for absolute accesses.
For example, this probe resolves all 78 relocated words after a build.

```sh
.venv/bin/python tools/trycc.py -p game -O2 -G8 src/shared/gs_triangles.c 0x8005AC90 1752 --section-base .rodata=0x80023F30
```

The units listed in `LOCAL_BSS` supply storage in their own sections.
Their build omits the common flag. Verify the linked addresses after
changing those sections.

Two MISSEL objects still need `GP_EXTERNS`. ASPSX 2.21 mode uses absolute
addressing for offsets into common structures. This affects the +2 and
+4 stores in `task_transform` and the +3 unaligned loads in `task_bodies`.
Mode 2.70 changes the scheduling and immediate instructions as well.
For the general procedure see [Stagecoach's guide](../tools/docs/agents.md#small-globals-shared-across-objects).

### Data boundaries and remaining probe gaps

Compare section lengths as well as instructions when moving read-only
data into C. The MISSEL hex alphabet occupies 16 bytes at offset 0x60.
GCC 2.6.3 emitted a seventeenth byte for a string initializer, even with
an explicit array bound. The byte initializer preserves the exact size.
The difficulty and start prompts are in `missel/data/27C.rodata`. The
briefings follow the map step table in `missel/data/3D0.rodata`. The card
prompts follow the shop update table in `missel/data/1ADC.rodata`.
LOADER queues numeric resource IDs from 572 bytes of read-only tables
and 18 bytes of small data in `loader/queue_files`. Two bytes of alignment
padding follow the small data. The loading text starts at 0x304 within
the image, in `loader/data/304.rodata`. These splits preserve all reviewed
asset offsets and the size excluded from the data metric.

Use `trycc.py --section-size .rodata=16` to catch the extra byte before
linking. GAME and GAMEVS also use explicit initializers for this reason.
The MISSEL CD table now occupies 0x80 through 0xB7. The TITTLE text at
0x274 follows the object dispatcher table. Open cases include scheduling
unaligned loads in the TITTLE hex renderer and checking the phase
bounds used by the graphics angle helpers.

At 0x80041160 in LOADER, resetting SPU DMA starts a new routine after the
BIOS event stub. The seven copies each have four bytes of alignment
between these functions. Splitting them removes 28 padding bytes from
the detected code size.

The sound tick mode table ends at the sequencer control table in each
sound library. The TITTLE mode table splits the preceding raw section.
The memory card prompts still occupy 0x364 through 0x3D7 in the image.
Their section now starts at 0x308. The asset count is unchanged.

For a named small extern, Stagecoach now handles both halves of an
unaligned word access. Check the offsets on both relocations when
probing with `--gp-extern`. The build lists the externs per object and
keeps the small-data threshold separate from the symbol list.

### Shared sound routines

In LOADER, `openSoundBank` at 0x80039108 takes a short allocation mode.
In `bendSequenceNote` at 0x8003ADAC keep the original argument words
across program selection and narrow the comparisons inside the voice
loop. Both the positive and negative bend paths use the remainder for
fine pitch, but their divisors differ.

The fixed-address allocator at 0x80044520 now matches in seven programs.
Keeping the current block pointer live across the loop exit preserves
the terminal block check. The sequence initializer in MISSEL and TITTLE
uses ASPSX 2.09 mode and expanded division. The separate track initializer
at 0x80065414 in MISSEL uses `scripts/track.py` to reuse temporary
registers in the last two header byte gathers.

### Program-specific scheduling and alignment

In the LOADER flight update at 0x8002ABF8 the two signed divisions
use `break 7` for a zero divisor and `tge zero, zero, 93` at offsets
+808 and +1348 for overflow. Use ASPSX 2.09 mode, `--expand-div` and `--march mips2` for these traps.
Mode 2.09 disables the ordinary common GP handling, so this unit uses
the explicit extern list. The fade loop keeps the base address live.
The counter accessors instead use ASPSX 2.60 mode across seven programs.

The GAMEVS HUD number routine computes a remainder from a caller stack
argument before saving the remaining registers. The prologue pass
restricts this scheduling to a positive immediate divisor and distinct
save slots in the current frame.

The MOVIE MDEC diagnostics occupy 169 bytes of read-only data at the
start of the image. With four-byte subalignment the next section starts
at 0xAC. Splitting at 0xA9 would include three bytes of padding twice.

### Geometry and gameplay matches

Use the projection and lighting macros in `include/gte_io.h` with the
assembler definitions in `include/gte_macros.inc`. Check the linked image
for every program that includes a shared unit. The packed trigonometry
table used by `shared/euler` has a different address in each program.
A probe with unresolved table relocations only verifies the instruction
sequence.

Both versions of `linkMissionModel` copy the 72-byte model class table
to the stack at offset 16. The first lookup explicitly uses that offset
to avoid caching the address. Recheck it if the local layout changes.
MISSEL's memory panel needs a small-data threshold of 8 and the six
externs in the Makefile. The threshold alone leaves the address loads
in the wrong form.

### Packet scheduling and branch slots

The shared GTE packet loops read one face ahead. The empty-batch test
still loads the ordering table base. `scripts/packet.py` puts that load
in the branch slot only when both successors leave enough time for it.
The same pass preserves the two-way winding test used by the SDK. The
first normal loads on either outcome in the lit variants. For the
visibility tests and triangle emitters, turn off delayed branch filling
and shorten jumps that lead directly to a leaf return.

The subdivision functions use the scratch buffer as a recursion stack.
Their packet writers take corner pointers in t0 through t3 and update a0.
The packet pass schedules consecutive plane comparisons in delay slots
and redirects the long-vector branch past a shift already in its slot.
Keep the space in `.set noat` here. The assembler frontend drops the
tab-separated directive, which leads to warnings about register 1.

The sequence parameter handler marks a private stack slot for the
track argument. The slot pass moves the halfword spill there and fills
two delay slots in the marked unit. The title hex printer uses
`--space-pairs` to keep a load delay between unaligned word halves.

The terrain and heading code uses `scripts/slot.py` after the frame
passes. It checks register use on both paths before moving a constant
into a comparison's branch slot. Run `scripts/test_slot.py` and
`scripts/test_packet.py` with Python when editing the passes. Always
check the complete images as well, since probes can leave relocations
unverified.

The root lookup helpers use the GTE leading-sign-bit count, round it down
to an even number and normalize the input before indexing a signed
halfword table. Keep the trapping arithmetic and both shifts. The packet
pass fills the local jump and return slots. The versus world-sprite
loop uses the slot pass to start scaling the next index on its back edge.

### Display and frame scheduling

The sprite pass moves the display offset load across a color store.
The packet arena and GS offset globals must be disjoint. The same pass
handles the model packet counter after the diagnostic call. The packet
pass also schedules the matrix stack diagnostics. Keep the explicit
store spelling in their delay slots to prevent a second expansion.

In the GAME world sprite and camera routines a global load precedes
the frame adjustment. The slot pass checks the saved registers and
stack offsets before moving it. MOVIE uses the epilogue options
`--address` for the buffer accessor and `--top-link` for the controller
stop wrapper. The compiler emits a call to `__main` at entry to MOVIE's
`main`. Its local implementation is empty.

Run each `scripts/test_*.py` with the project Python after changing
these passes. Run the full image comparison to check the relocations.

The mission placement loop loads three bytes from overlay RAM while
resetting the active indexes. The slot pass requires consecutive byte
addresses outside the boot stack. MOVIE's `readMoviePad` uses ASPSX
2.50 mode and `--short-jumps` to encode nearby forward jumps as
unconditional branches without changing their delay slots.

### MOVIE controller setup

The two controller routines at `0x800245C8` and `0x800246C8` match with
GCC 2.6.3 at `-O1 -G0 -fschedule-insns2` and ASPSX 2.50 mode. The
original compiler is unknown. The build applies `scripts/pad.py` only to
these two objects. It schedules split address loads, places the link at
the top of the 24-byte frame and fills the diagnostic call delay slot.
The comparison branch skips the redundant zero assignment at
`0x8002472C` because its delay slot already sets the result to zero.
Keep the copy when comparing the linked image. Run
`python scripts/test_pad.py` to check the scheduling rules.

### Runtime and graphics assembly

The US report counts 1,533,804 matched code bytes. C objects account
for 5,381 entries and 1,530,332 bytes. The remaining 275 entries are
handwritten assembly. The `config/usa/hasm.<program>.tsv` inventories
record the linked address, symbol, size and evidence for each. Stagecoach
checks the first three fields against the standalone ELF functions.
A duplicate or stale entry fails report generation. A newly split
function needs its own review before it can earn assembly credit.

| Kind | Entries | Bytes | Why they remain |
| --- | ---: | ---: | --- |
| BIOS calls | 227 | 2,724 | Three instructions load the vector, jump and set the function number in the delay slot. |
| Startup | 8 | 300 | The boot program has 188 bytes of initialization. Seven 16-byte entries set gp and jump to main. |
| Critical sections | 16 | 256 | Each program has two syscall wrappers. |
| Subdivision entries | 24 | 192 | Eight two-instruction entries per graphics program initialize the scratch pointer and recursion depth before falling into the existing C routine. |
| **Total** | **275** | **3,472** | |

Keep the alternate entries separate when testing changes to function
boundaries. For example, GAME 0x8006D000 sets up the first call while
recursive calls enter `gsSplitF3` directly at 0x8006D008. A standalone C
wrapper would introduce a second call or return. Changing how these
entries or the isolated no-ops are classified would affect the report.

### Text padding

[The padding list](../config/usa/text_padding.tsv) covers 58 zero words
previously labeled as separate functions. Each begins an assembly split
immediately after a return and its delay slot. The original images have
no direct branch, jump or stored absolute pointer to these addresses.
For example, MOVIE has three zero words at `0x8002484C` before the first
BIOS wrapper. Only the first had a function label.

After splat, `scripts/text_padding.py` keeps the word and global symbol
but removes its function type and size. A stale address or changed
instruction fails the split. These 232 bytes stay in the image outside
the code totals, just like the alignment words between BIOS wrappers.
Run `make split` before `make report` after changing these boundaries.

### Checking recovered storage

The executable omits the zero-filled sections. `make verify` also runs
`scripts/check_bss.py` to compare linked BSS addresses against the US
symbol pins. The script requires both the recovered buffers and the
next known symbol in each group. For example, reversing the MISSEL tag
arrays leaves the same overall size but swaps their addresses.

| Program | First byte | End, exclusive | Use |
| --- | --- | --- | --- |
| MOVIE | 0x8004D1B8 | 0x800B2BDC | Two 160 KiB decoder inputs, 24 × 240 output words, 32 sectors and the 36-byte display state |
| GAME | 0x800A4F30 | 0x800E4F30 | Two 128 KiB packet buffers selected by the active buffer index |
| GAMEVS | 0x80074A58 | 0x8007CA58 | Four ordering tables of 2,048 tags |
| GAMEVS | 0x80089830 | 0x800C9830 | Two 128 KiB packet buffers |
| MISSEL | 0x800A7EB0 | 0x800B7EB0 | Two pairs of 4,096-entry ordering tables |
| TITTLE | 0x80136598 | 0x8013BF98 | Twelve pages of sixteen 120-byte glyph bitmaps |
| TITTLE | 0x8013FD34 | 0x80142C14 | Two 6,000-byte packet buffers |

GAME's data contains two words that splat resolves inside the second
packet buffer. The linker keeps both interior aliases relative to
`gFlightPackets`. Whether the words are intentional pointers is unknown.
The MOVIE playback object uses `GP_EXTERNS` for the stream globals so
accesses to the fields of `DiscPos` use the original short addressing.
