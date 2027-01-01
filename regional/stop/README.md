# STOP across regions

After extracting all three data tracks, run these checks from the repository root.

```sh
.venv/bin/python regional/stop/check_storage.py
.venv/bin/python regional/stop/check_tables.py
```

## Storage

| Release | Candidate start | Candidate end | Packet start | Following image object |
| --- | --- | --- | --- | --- |
| US | 0x8008D000 | 0x800970CC | 0x8009497C | 0x800968BC |
| Europe | 0x8008D024 | 0x800970F0 | 0x800949A0 | 0x800968E0 |
| Japan | Unknown | 0x8008C010 | 0x80089838 | 0x8008B778 |

Ends are exclusive. All three STOP headers record zero for the BSS
address and size. Keep those fields zero when rebuilding. These
inferences help identify references to uninitialized storage. They
cannot establish which bytes are cleared at runtime.

* [Voice flushing](../../src/shared/voice_flush.c) reads and clears the
  low and high pending key-off masks before writing the SPU registers.
  The two masks occupy the last two word slots of the recorded BSS in
  all 18 other secondary executables across the three releases. STOP
  uses the same load and clear sequence. The inferred end allows one
  word for the high mask, including alignment after the halfword.
* In US and European TITTLE the word after the GP-relative
  `gGsSubdivision` field is the recorded BSS start. STOP uses the same
  [node sorter](../../src/shared/gs_sort_node_batch.c) and field layout.
  Both Japanese programs address this field separately, so the same
  inference would be unreliable there.
* [Frame rendering](../../src/stop/frame.c) selects one of two 4,000-byte
  buffers. Independently locating the object assigned by
  [image initialization](../../src/stop/scroll.c) bounds exactly 8,000
  bytes in every region. Japan moves different globals by different
  amounts. A single displacement from US addresses would misplace them.

## Script tables

The checks compare 22 row pointers and 19 handler records per region.
The 17 nonempty Shift-JIS lines occupy the first 0x20C bytes of each
load image, including aligned string terminators. Japan stores the lines
in forward order. The US and European tables walk them in reverse
address order. All three yield the same text, four blank lines and
a final marker. The check keeps the strings local.

European handler addresses are 0x24 above their US counterparts.
[Japanese handler addresses](handlers.jpn.ld) are inferred from table
order and argument counts. Matching this table does not imply that
the handler implementations have all been matched.
