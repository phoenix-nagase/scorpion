# US boot program and handoff

The resident program chooses what runs next by reading the 32-bit word at
`0x80010000`. Its first choice is **MOVIE**, even though LOADER is first in
the file table. Each secondary executable occupies the same address range
starting at `0x80023000`. See [US executable layout](build.md) for the
individual entry points and memory ranges.

These findings come from static analysis of the US build. Addresses below
are runtime addresses. Name the executable when citing an address in the
shared load range.

## Program selection

The first seven entries in the boot file table at `0x80019950` identify
the programs. Boot uses the same index for file lookup and for a 60-byte
BIOS execution record. The record addresses follow from the pointer
calculation at `0x80013D54` and the base passed at `0x80013C34`.

| ID | Program | Execution record |
| ---: | --- | --- |
| 0 | LOADER | `0x8001FDEC` |
| 1 | MOVIE | `0x8001FE28` |
| 2 | GAME | `0x8001FE64` |
| 3 | GAMEVS | `0x8001FEA0` |
| 4 | TITTLE | `0x8001FEDC` |
| 5 | MISSEL | `0x8001FF18` |
| 6 | STOP | `0x8001FF54` |

1. At `0x80013B2C`, boot clears 2,048 words starting at the address held
   in `0x8001BDC0`. The cleared region is `[0x80010000, 0x80012000)`,
   immediately below boot. At `0x80013B94` it sets program ID 1 and the
   halfword at `0x800101BE` to `0x8102`.
2. Boot builds a file index, then prepares all seven execution records.
   The routine at `0x8001455C` reads one sector per program. At
   `0x800147FC` it copies 15 words from header offset `0x10` into each
   record. It advances the indexed disc position by one sector, reduces
   the sector count by one and sets the destination from header offset
   `0x18`. Subsequent reads therefore skip the header.
3. The loop at `0x80013C44` overrides the stack fields in each record.
   Offset `0x20` becomes `0x8001FDE8` and offset `0x24` becomes zero.
   These runtime values differ from the stack address in the disc headers.
4. At `0x80013CDC` boot queues the selected ID and sets the pending count
   to one. It advances the read state once per frame until the count reaches
   zero. At `0x80013D8C` it calls the BIOS Exec stub at `0x80014C60`
   with the selected record. The two additional arguments come from stack
   slots with no visible initialization in this function. Their meaning
   remains open.
5. After Exec returns, boot calls the routines at `0x80018C04` and
   `0x80016FC8` and loops to `0x80013CDC`. This skips the initial clear,
   preserving the selection and other state written by the last program.

## Shared state and an example transition

MOVIE reads the halfword at `0x800101BE` at `0x80023A6C`. The low 15 bits
index a file record. Bit 15 affects a playback argument, but its intended
meaning is unresolved. At `0x80023B18`–`0x80023B88` MOVIE chooses the
following transitions.

| File ID | Program selected on return | Change to file selector |
| --- | --- | --- |
| `0x102` | MOVIE (1) | Set to `0x103` |
| `0x103` | TITTLE (4) | Unchanged here |
| `0x104` | TITTLE (4) | Unchanged here |

This explains the startup path through MOVIE twice and then TITTLE.
MOVIE also writes the chosen ID to `0x800101C0`. Boot reads the first
word at `0x80010000` for dispatch. The second copy's role remains open.

Several programs cache the common base address in their own globals.

| Program | Store site | Pointer location |
| --- | --- | --- |
| GAME | `0x800249E8` | `0x8009D7A4` |
| GAMEVS | `0x80024414` | `0x8008485C` |
| STOP | `0x800248C4` | `0x80093AA4` |
| TITTLE | `0x800249B8` | `0x8013D3BC` |

STOP writes 1 to `0x80010008` at `0x80024DF4`. TITTLE reads that word
at `0x800249C0` and uses it to choose an initialization path. The purpose
of this flag still needs confirmation.

## Disc index and read state

At `0x80013BB8` boot passes 322 source entries of 12 bytes each to
`0x80013DCC`. This routine builds 16-byte records starting at
`0x800101F4`, ending before `0x80011614`. The lookup at `0x80013F58`
walks by 16 bytes until it finds the requested ID. MOVIE independently
forms the same base at `0x800239A8`–`0x800239B8` and indexes by the same
stride at `0x80023A98`.

| Record offset | Width | Observed use |
| --- | ---: | --- |
| `+0x00` | 2 | File ID assigned from loop index |
| `+0x04` | 1 | Copied from source offset 8, meaning unknown |
| `+0x06` | 2 | Sector count, byte length rounded up to 2,048-byte sectors |
| `+0x08` | 4 | Read destination |
| `+0x0C` | 3 | Disc position used for seeking |

The read routine at `0x800142CC` resolves file IDs in state 0, positions
the drive in state 1, starts the read in state 2 and polls in state 3.
The successful completion path at `0x800144F4` decrements the outstanding
count and advances the current index. The following labels describe use
within boot. They are working names for future matching.

| Address | Role | Evidence |
| --- | --- | --- |
| `0x8001BDC0` | Pointer to shared state, also boot gp base | `0x80013B30`, `0x80013DE8` |
| `0x8001BDC4` | Pending file count | `0x80013CFC`, `0x80014500` |
| `0x8001BDC8` | Current index in the request list | `0x80014404`, `0x80014534` |
| `0x8001BDCC` | Last read poll result | `0x800144A8` |
| `0x8001BDD0` | Read state | `0x800143C4` |
| `0x8001BDD4` | Countdown reloaded to 240 on read error | `0x80014314`, `0x800144D0` |
| `0x8001BDE4` | Pointer to file index | `0x80013DF8`, `0x80013F70` |
| `0x8001BDE8` | Frame counter | `0x80013A7C`, `0x80013AC8` |
| `0x800223F8` | Requested file IDs, 16-bit elements | `0x80013C08`, `0x80013CF0` |
| `0x80022424` | Resolved record pointers | `0x800140F0`, `0x800145EC` |

Only the first seven slots of the request arrays are established by this
initialization sequence. Their full capacities and the remaining shared
fields need evidence from other callers.

## Remaining questions

The matched C preserves the uninitialized arguments passed to Exec.
Treat these as a property of this build. The receiving programs may
ignore the arguments. Verifying their use needs further analysis.
The write at `0x80014494` clears `gReadUnknown` at `0x8001BDE0`.
Its purpose is unresolved. The identities of the callback wrappers are
inferred from their dispatch table and the calls around Exec.
