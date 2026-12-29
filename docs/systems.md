# US program matching notes

The addresses below refer to the executable named in each section. All
secondary programs load at the same address. Use the program selector
when checking a match. Names describe observed behavior and can change
as more callers are recovered.

## GAME and GAMEVS

| Group | GAME start | GAMEVS start | Functions in each |
| --- | --- | --- | --- |
| HUD sprite setup | 0x80025B40 | 0x800271BC | 1 |
| Pool searches | 0x8002DCD0 | 0x8002B9A4 | 3 / 2 |
| Movement and setters | 0x80031D00 | 0x8002E2BC | 10 |
| Positioned sound | 0x800389F0 | 0x800353EC | 2 |

Both games initialize two sprites and queue sounds into 16 slots.
The queue returns 1 when full. Reset leaves the word at offset 0x10
untouched. Both paths use the same C objects.

Small object searches cover 32 entries in GAME and 16 in GAMEVS. Effect
searches cover 96 and 64 entries respectively. Both initialize two scale
fields to 4096. GAME also clears the word at offset 0x94.

Both movement routines clamp Y against an upper limit. The following
eight setters access fields 0x10 bytes farther into the GAMEVS record.
For example, the GAMEVS setter at offset 0x160 corresponds by sequence
to GAME offset 0x150. An isolated strict twin at 0x160 would suggest
a different pairing. Leave these field names open until callers confirm
their roles.

The HUD draw loop remains in assembly because GCC replaces a division
in the remainder calculation. The GAMEVS object search at 0x8002B920
also remains open because the index multiplication differs.

## TITTLE and MISSEL

The save groups begin at 0x8002F6A4 and 0x8003CEC8 respectively. Eight
396-byte slots follow a 512-byte header. The checksum adds each of the
first 197 halfwords and its zero-based index modulo 65536. On failure,
both programs preserve the 376-byte payload, clear the next 18 bytes
and replace the checksum. TITTLE also reports the error.

The independent comparison routine checks 0x3FB words. The controller
initializer supplies two 16-byte buffers. Both routines link from shared
sources. The save groups use different optimization settings.

Two TITTLE callbacks change pairs of menu entry flags. The corresponding
option labels are unknown. MISSEL appends and removes IDs in two lists.
The list sizes are inferred from adjacent fields and serialization.
Removal shifts the remaining entries and resets the primary index
when removing from the primary list.

## MOVIE

Nine routines from 0x80023ECC up to 0x8002459C handle buffer setup,
stream control, frame retrieval and slice upload. The frame reader
checks two signature words, updates the display rectangles when the
dimensions change and centers the image. The callback advances the
slice horizontally and switches output buffers after the final slice.

The stream unit uses -O2 -G8 and owns 44 bytes of small data starting
at 0x8004D138. The disc position immediately before them remains external.
The main dispatcher and the precise callback signature still need work.

## LOADER

The dispatch unit starts at 0x80024040. Its main loop alternates two
frame buffers, resets four ordering tables, runs updates, flushes the
text queue and presents the frame. On exit it copies the next program
ID from offset 0x1BC in shared memory to the first word at 0x80010000.
The number formatter and text flush match separately. Glyph setup and
the underlying text writer at 0x80024530 remain open.

## TITTLE menu scripts

The 35 consecutive handlers at 0x80029ACC–0x8002B098 (end exclusive)
use the argument count from the opcode table to advance the program
counter. Waiting handlers can return with the same counter. Clearing
flag 2 resets the object's state and walks two linked lists to reset
its scripts. Positions generally use eight fractional bits. The lower
value handler compares against a scaled target but clamps against the
unscaled argument, as in the executable.

The six-way channel switch owns the 24 bytes at 0x800232A8. The next
raw read-only data split starts at image offset 0x2C0. The card prompts
remain in that split and still count as assets.

## Flight and disc updates

Pitch and roll damping approach zero without crossing it. The inferred
rate fields at 0x154 and 0x164 move by 0x10 in GAMEVS. Compare both
routines in order before transferring names between the programs.

Both programs copy up to 25 disc IDs, stop at zero and initialize the
mixing coefficients. The callback copies eight result bytes on status
1 and sets a completion flag on status 4. Its status parameter matches
as an int. Revisit the byte-sized SDK callback prototype when matching
the registration site.

The decompressor and texture upload remain in assembly. For the fixed
point multiply at GAME 0x800313C8, the tested assembler modes emitted
two fewer no-ops after the product read. Check instruction scheduling
before changing the arithmetic.

## Campaign saves and menu rendering

TITTLE and MISSEL copy between the live campaign and a 396-byte slot.
The slot stores three options, a 2 × 4 × 14 binding table, progress,
two 16-entry ID lists and a 32-entry secondary list. Flags start at
byte 376 and the checksum occupies the last two bytes. Restore handles
out-of-range counts and masks flags. The TITTLE copy matches at -O1
and MISSEL at -O2. Keep the live state and serialized layout separate.

TITTLE walks a circular row list and reads pairs of character bytes.
It expands glyphs from the BIOS font, uploads each glyph into a 4 × 16
rectangle in VRAM words and waits for drawing to finish. The scrolling
update and controller reader still need matching.

## Graphics and resources

All seven overlays share GPU packet setup, queue and draw operations,
image transfers and reverse ordering-table clearing. The coordinate
encoders vary the field widths according to the GPU type. Forward
ordering-table clearing still differs in instruction order.

GAME and GAMEVS read texture metadata from the mode word. For indexed
images the palette block length locates the pixel block. The other path
leaves the palette fields untouched. Both camera initializers still
differ by two words in the return sequence.

MISSEL links each 20-byte model record to a 28-byte object in the mesh
and clears its first word. The routine that maps the mesh offsets before
linking remains in assembly. GAMEVS range culling and option tinting
also remain open.
