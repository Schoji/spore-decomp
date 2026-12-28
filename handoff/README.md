# Unfinished work for the batch of pull request 2424

Not for merging. `<address>.cpp` = best version so far of an unfinished function (target file and flags at the top), `<id>.md` = notes per list, `lessons.md` = what helped.
Sizes are ours / original.

## Finished (18), on branch `match-gameplay-creature-batch`

`0x009d3b50` `0x009fa9a0` `0x009fa310` `0x00b84270` `0x00cea1a0` `0x00b8bba0` `0x00bf78d0` `0x00c4a220` `0x00c47e20` `0x00c4e570` `0x00cfe160` `0x00d084d0` `0x00d56070` `0x00d5d880` `0x00d6e910` `0x00eb3c70` `0x01070290` `0x0110cec0`

## Started (6)

- `0x00b43290`, a5: 1138 / 1138 bytes, one instruction (`add esp, 0xc`) two places too early; contains probe locals, do not merge as is
- `0x00bd3750`, b5: analysis only, no code
- `0x00d11f80`, b5: 1367 / 1367 bytes, 85 differing diff lines, registers and stack slots
- `0x00d9a4a0`, c5: 1216 / 1216 bytes, two spots in the last block (about 9 instructions)
- `0x00eaf8d0`, d5: 1079 / 1051 bytes, frame 0x20 / 0x18
- `0x0102d1b0`, d5: 1569 / 1569 bytes, 10 bytes differ, ebx and ebp swapped in one loop

## Untouched (26)

- a5.md: `0x009c52a0` `0x00a03f50` `0x00ac7120` `0x00adf840` `0x00ae00d0` `0x00af4870` `0x00afdfe0` `0x00b489d0` `0x00b40a20`
- b5.md: `0x00c25530` `0x00c01f90`
- c5.md: `0x00e0d940` `0x00e1d020` `0x00e1eab0` `0x00e32580` `0x00e46880` `0x00e87600` `0x00e89f80`
- d5.md: `0x00e8d880` `0x00e97350` `0x00e98500` `0x00ebf5b0` `0x00fe76d0` `0x00fe8f70` `0x00bd1cd0` `0x00ec2470`
