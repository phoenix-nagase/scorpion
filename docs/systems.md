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

The mission loop handles the countdown, pause and frame updates. GAMEVS
runs its own round loop. Its HUD number routine needs the stack argument
scheduling described in [the build notes](build.md). GAMEVS
uses `findFreeObject` at 0x8002B920. In GAME, `loadMissionPlacement`
reads packed coordinates from 0x801F2000. The last five arguments to
`placeSpecialObject` occupy outgoing stack slots starting at sp + 16.
Check the stack layout after changing the function or its prototype.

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

The stream unit uses -O2 -G8 and owns 56 bytes of small data starting
at 0x8004D12C. The two mix settings occupy eight bytes. The four-byte
disc position follows at 0x8004D134. Playback writes the minute, second
and frame fields before the stream code seeks to that position.
The main dispatcher configures the stream and playback buffers and
selects the controller skip mask. The exact callback signature needs
further review.

`initMoviePad` registers two 34-byte buffers with the BIOS, fills both
with 0xFF and saves the initial controller status bytes after starting
polling. `moviePadChanged` returns 1 if either status changed and 0
otherwise. Both routines report an error and return -1 for a nonzero
mode. See the [controller build notes](build.md#movie-controller-setup).

## LOADER

The dispatch unit starts at 0x80024040. Its main loop alternates two
frame buffers, resets four ordering tables, runs updates, flushes the
text queue and presents the frame. On exit it copies the next program
ID from offset 0x1BC in shared memory to the first word at 0x80010000.
Glyph setup and the text writer at 0x80024530 share the glyph unit.
The number formatter and text flush match separately.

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
are in the split starting at 0x308 and still count as assets.

## Flight and disc updates

Pitch and roll damping approach zero without crossing it. The inferred
rate fields at 0x154 and 0x164 move by 0x10 in GAMEVS. Compare both
routines in order before transferring names between the programs.

Both programs copy up to 25 disc IDs, stop at zero and initialize the
mixing coefficients. The callback copies eight result bytes on status
1 and sets a completion flag on status 4. Its status parameter matches
as an int. Revisit the byte-sized SDK callback prototype when matching
the registration site.

GAME and GAMEVS load texture packs
and upload pixel and palette rectangles. They share a Q12 multiply that truncates toward zero. Its signed C arithmetic
assumes the product and its magnitude fit in a 32-bit signed integer.
The target reads only the low word of the product.

## Campaign saves and menu rendering

TITTLE and MISSEL copy between the live campaign and a 396-byte slot.
The slot stores three options, a 2 × 4 × 14 binding table, progress,
two 16-entry ID lists and a 32-entry secondary list. Flags start at
byte 376 and the checksum occupies the last two bytes. Restore handles
out-of-range counts and masks flags. The TITTLE copy matches at -O1
and MISSEL at -O2. Keep the live state and serialized layout separate.

TITTLE walks a circular row list and reads pairs of character bytes.
It expands glyphs from the BIOS font, uploads each glyph into a 4 × 16
rectangle in VRAM words and waits for drawing to finish. The title pad update
passes through new presses, starts repeating held buttons at tick 30
and repeats every five ticks. Some out-of-range navigation paths retain incoming register values.
The source marks these compiler constraints explicitly.

## Graphics and resources

All seven overlays share GPU packet setup, queue and draw operations,
image transfers and both ordering-table clears. ClearOTag uses a 24-bit
address field and an eight-bit length. The coordinate encoders vary the
field widths according to the GPU type.

GAME and GAMEVS read texture metadata from the mode word. For indexed
images the palette block length locates the pixel block. The other path
leaves the palette fields untouched. Both camera initializers match with the
return delay slot scheduling described in [the build notes](build.md).

MISSEL links each 20-byte model record to a 28-byte object in the mesh
and clears its first word. GAMEVS selection tinting uses the low four
bits of the packed ID to identify the highlighted option.

GAME, GAMEVS and MISSEL share polygon dispatch and subdivision routines.
Their ordering table entries use the projected depth, the table offset
and a shift. The subdivision work buffer extends beyond the named corner
array, with additional links starting at byte 168. Treat the structure
as a partial layout. The second buffer in one MISSEL G4 path omits the
count argument.
GAME and GAMEVS use separate jump tables for the same sorting code.

## Flight controls, targets and effects

GAME reads the controller at 0x80031BF0. For a digital pad (0x41) or
neGcon (0x23), it inverts the two button bytes, then keeps the newly
pressed bits with `(current ^ previous) & current`. In neGcon mode a
value above 184 in byte 7 also sets bit 2. A mismatched pad clears the
button word. GAMEVS packs port one in the low half and port two in
the high half before computing new presses. When a neGcon is connected
with neGcon mode disabled, GAMEVS writes the low byte of the address
of `gTwistCenters` (0x84) to byte 4 of the corresponding pad buffer.

The GAME view toggle alternates between two states. GAMEVS adds a search
for active objects other than type 2, scanning through slot 64 inclusive.
The GAME targeting routine instead checks slots 1 through 63. Target zero
takes two assignments from active objects other than type 2 to saturate.
Other targets take one assignment from a different object.

Both gun routines start a four-tick burst. Its field moves from offset
0x12C to 0x13C in GAMEVS. Both effect pools use a 0xA4-byte record.
The drift update advances the animation every other tick and adds the
velocity on each update. GAME takes its initial scale from the timer.
GAMEVS starts at frame 9 and grows the horizontal scale by 256 per tick.
The flash update fades each channel from 48 to zero in twelve steps.

Run `make test-gameplay` for synthetic host checks of input transitions,
speed, targeting, waits, firing, ordering, effects, campaign unlocks,
object placement and TIM/TMD resource headers. These checks use
no disc data. Use `make report` to check the linked PS-X images separately.

Both programs clear a target's child link only if it still points to the
object being released. They decrement the active parent's nonzero count,
clear the object's active flag and set its target and health to -1.

GAME and GAMEVS initialize aim rings and radar sprites, draw queued
text and start or stop sound cues. Some object records describe only
fields accessed by the matching function. Check the complete pool stride
before using these records for array indexing.

## Timing and shared drivers

VSync with a negative mode reads the vertical blank count. Mode 1 reads
the elapsed timer value. Other modes wait for the target count and then
the next blank. The callback installer only defines its previous-handler
result when vertical blank handling is enabled.

The GPU driver uses a 64-entry circular queue. Each 76-byte entry holds
a command, two arguments and space for 16 packet words. When a packet
is copied, the entry points at its own storage. The drain routine waits
for DMA completion before notifying the drawing callback. The display
start calculation handles both GPU types.

The sound tick and sequence controls match in all seven overlays. The
three sound bank opening wrappers also match in LOADER, GAME, GAMEVS,
TITTLE and MISSEL. Keep these wrappers separate from the tick routines
because their placement varies by program.

## GAME radio captions

The Japanese pause screen at 0x800255B8 toggles the caption setting
with button masks 4 and 8. It selects the on or off label and shortens
the cue timer to one tick when disabling captions. Save and restore
use bit 1 of the mission flags. The corresponding US variable at
0x8009DAE8 is `gCaptionsDisabled`. US restore sets it to one and save
clears the bit. Sound playback still runs before the flag gates
`loadCueText`, and the cue panel checks the same flag.

## Mission objects and aircraft speed

In GAME the pointer table and the contiguous object pool have different
bounds. Target selection walks slots 1 through 63. Mission counts scan
63 records of 0x19C bytes and group them into 73 model totals. The end
count subtracts survivors from each initial total and floors it at zero.
The counters are reset by the initial pass.

Nearest-threat selection checks type 1, active state, positive health and
a model below 32. It accepts ties, so a later slot wins at equal distance.
Models 5, 6, 7 and 19 have additional range limits on difficulties 1 and
2. The ordering routine compares the same distance field and shifts both
words of each entry when reserving a slot.

The speed helper at 0x80040558 first checks whether the target is within
4096 units. Inside that range it snaps to the target and clears acceleration.
Outside the range it changes speed by the current acceleration and adds
eight to acceleration up to 4096. Model-specific limits apply afterward.
The mission bonus and unlock routines use the same flag array. At stage
19 in mode 2 the unlock test checks flags 1 through 17 and difficulty.

## Fixed-point math and resources

LOADER, GAME and GAMEVS share the six-step CORDIC routine, quadrant
reduction, logarithm, arctangent and square-root routines. RotMatrix also matches
in STOP, MISSEL and TITTLE. GAME has two candidate instruction sequences
for the matrix function. The matched one calls the adjacent sine and
cosine routines. Check call destinations before labeling the other.

LOADER and MISSEL advance the TIM cursor in words, including the optional
palette. TMD vertex, normal and primitive offsets use the first object
as their base, even when reading a later object. The host tests cover
consecutive images, a rejected marker and the second object of a model.

## CD and sound interrupts

The dispatch table entry at offset 0x14 receives the vertical blank
handler installer during interrupt startup. The wrapper is now named
VSyncCallback. The CD service routine uses a five-entry jump table and
separate ready and sync responses. The read request keeps a destination,
cursor, sector count, retry state, deadline and saved callbacks. All
eight programs use the same initial read command sequence.

The SPU transfer path selects DMA or manual writes. DMA rounds the byte
count up to 64-byte blocks. Completion calls the registered handler or
delivers the event used by polling. Sound bank, sequence and transfer
code use the original data from the local disc image.

The shared voice code splits 24 voices into two key masks at voice 16.
Silencing a sequence clears its active voices and removes key-on bits
for voices being turned off. Scaled volume uses a factor of 129. The
reverb parameter writer uses one mask bit per register and writes all
32 registers when the mask is zero.

MISSEL's menu container allocator at 0x8002BDA0 compares the incoming
value of s0 against -1. The C uses an empty register constraint to keep
this behavior. The allocation searches assume a contiguous range is
available. ResetGraph also leaves the successful return value unspecified.

The sequence table initializes 168-byte track records. Note events scale
velocity by channel volume, and a zero velocity stops the note. Pitch
lookup uses 16 steps per semitone. The SPU allocator merges adjacent free
blocks, sorts by masked address and folds trailing free space into the
last block. Both ordinary and fixed-address allocation now match.

The two track fades, tempo adjustment and tone envelope encoder match
across seven sound libraries. Even ticks that skip a volume change refresh
the two cached channel levels. The stereo note helper maps equal levels to
pan 64, uses the louder channel for volume and scales the quieter channel
relative to it.

The triangle batch functions share C and jump tables across GAME,
GAMEVS, STOP, MISSEL and TITTLE. The two grid initializers use a register
constraint to preserve the incoming saved register value. Its meaning
at the call sites still needs investigation.

The graphics batch dispatchers now include model and polygon sorting.
The trigonometry helpers assume a valid phase. Their return value outside
that range is undefined. The STOP menu also has its own script dispatcher.

The shared sound code includes voice initialization, priority selection,
noise playback, pitch bend, track volume and sequencer metadata handling.

The stream-ready callback is shared by the executable and all overlays.
The SPU controller dispatches IRQ, transfer, noise, pitch modulation,
reverb and key commands across seven overlays. Its temporary register
constraints preserve the 16-bit hardware accesses. Voice release and
pitch changes check channel ownership before applying updates.

VoiceRequest groups the sequence, program and tone state used to set up
a channel. Some callers still address individual fields by their earlier
symbol names. The sample and noise paths have distinct panning rules.
The incoming argument in the
cruise rule remains a candidate for call-site review.

The sequence note launcher gathers tones that contain the requested key,
then allocates a channel for each tone. The direct program entry points
either choose a voice or use a caller-specified channel. The shared card
code handles event state, directory access and save transfers in MISSEL
and TITTLE.

LOADER sorts file requests by disc position, polls reads and dispatches
the resulting buffers to image and sound handlers. The loading screen
runs a separate flight minigame. Its player and target code use the
sprite layout in `src/loader/sprite.h`.

MISSEL orders selection tasks by phase. Each task contributes grouped
nodes to a draw queue. The queue sorts models, sprites, lines and boxes
before drawing. The map icons and price panel use this menu code.

The shared SPU allocator accounts for alignment and reserved reverb
space before splitting blocks. The voice flush samples envelope levels,
records inactive voices and writes dirty registers to the sound hardware.

GAME and GAMEVS now include manual pitch control, gun bursts and missile
launches. The angle calculations and pitch updates retain register and
instruction scheduling constraints. In the GAMEVS gun burst, a volatile
array supplies three outgoing stack arguments for `playProgramVoice`.
This depends on the original compiler and stack layout. Recovering the
full call prototype while preserving the match remains open.

The controller unit at 0x8003836C in LOADER has five matching copies in
GAME, GAMEVS, STOP, MISSEL and TITTLE. Initialization saves the mode and
sets the button word to all ones. The read wrapper complements the word
after the BIOS call, so set bits represent pressed buttons.

GAME and GAMEVS now enter through C. Both initialize the disc playlist
and restore the shared state pointer. The single-player path saves
campaign progress after the mission. The versus path loops through round
selection and returns to program 4. The original GAME entry point copies
an unused nine-byte label. The pause display draws five characters with
changing horizontal spacing.

The LOADER flight update now matches, including the transition out of
the minigame. MISSEL includes the shop overlay, file sprites and model
loading. The inactive path of `updateShopShade` can reach the shrink
operation with an uninitialized group pointer. Check the caller's phase
invariant before using this C outside the matching build.

The SPU block splitter handles alignment gaps, terminal blocks and
reserved reverb space. Separate temporaries for each split case keep
the original register allocation without assembly constraints.

GAME's pilot action table dispatches to turn, roll and altitude
maneuvers. GAMEVS speed and altitude panels read fields at offsets
0x140 and 0x4C. The altitude panel uses the wide number drawing routine.

Seven programs share the fixed-address SPU allocator. It accounts for
the reserved reverb area, splits free blocks and merges adjacent free
ranges. MISSEL and TITTLE also share sequence allocation and setup.

The GAME ending loop changes the view at step 20 and exits at step 51.
Stage 19 uses a separate loop that begins fading at step 51. GAMEVS
animates the first player whose choice differs from the previous pair.
Its selection layout copies 33 records into the 64-entry effect pool.
Both programs update engine and wind voices at the end of the flight
update. These routines depend on GCC 2.6.3 argument evaluation order.

## Geometry coprocessor

LOADER, GAME, GAMEVS, MISSEL, TITTLE and STOP share the matrix, projection,
lighting and interpolation code. Use LOADER addresses when comparing the
copies. The matrix products start at 0x800305F0. The two in-place scale
routines at 0x80030FB0 and 0x800310D4 scale columns and rows respectively.
The blend routines starting at 0x800317C8 accumulate two weighted inputs.
Their shift mode determines whether the products use 12 fractional bits.

The transfer macros in `include/gte_io.h` use the same GTE mnemonics as
the assembly build. Callers control the delay slots. In particular, a
read of register 31 between two blend commands keeps the original timing
even though the caller discards the result. The far color uses control
registers 21 through 23, separate from the background at 13 through 15.

The Euler routines beginning at 0x80032CF8 use a packed sine and cosine
table. Its address varies by program. Each lookup wraps to a 12-bit
angle. The routines round down after individual products, so combining
two products before shifting can change the result. The rotations about
a single axis beginning at 0x8003349C instead shift after combining the
two products.
