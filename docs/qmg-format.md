# QMG format

All integers are little-endian. Bitstreams are read MSB-first.

## Container

A QMG file is a sequence of blocks. Every block starts with a 32-byte header.

| Offset | Size | Field |
| --- | --- | --- |
| 0 | 2 | magic `QM` |
| 2 | 2 | version (11 in the samples) |
| 4 | 4 | marker (`0x04380080` in the samples) |
| 6 | 2 | width |
| 8 | 2 | height |
| 10 | 2 | reserved |
| 12 | 4 | block size, including this header |
| 16 | 2 | total frame count |
| 18 | 2 | block index, 1-based |
| 20 | 2 | frames per second |
| 22 | 2 | flags |
| 24 | 4 | `c1` |
| 28 | 4 | `c2` |
| 32 | ... | payload |

`c1` and `c2` are payload offsets. Their meaning depends on the frame type.

## Frame 0

Frame 0 uses the `_A9LL` decoder and is independent of any previous frame. The payload is split into three streams:

| Range | Stream |
| --- | --- |
| `32 .. c1` | control bits |
| `c1 .. c2` | code bits |
| `c2 .. block_size` | side data, read as 16-bit values |

Example (`bootsamsung.qmg`, block 0): block size 99244, `c1` 47344, `c2` 69760.

The frame is decoded in 4x4 tiles, row-major. For each tile at `(x, y)`:

```
t = read2(control)
if t == 4:
    copy 16 u16 from side, row-major
elif t == 3:
    fill each row from the pixel immediately left of that row
else:
    bitmap = read_u16(side)
    d = (-1, -stride, -stride-1)[t]
    for r, c in 4x4:
        if bitmap bit (r*4+c):
            pixel = framebuffer[y+r][x+c+d]
        else:
            k = read3(codes)
            if k == 7:
                pixel = read_u16(side)
            else:
                idx = read_{k+1}(control) + (2 << k)
                pixel = (int16)(delta_table[idx] + framebuffer[y+r][x+c+d])
```

The deltas use 16-bit wraparound.

## Frames 1..N-1

Frames after the first use the `_ani` decoder. Bits start at byte 32. The literal pool starts at byte `c1` and holds 16-bit values. In the samples `c1` equals the block size, except when the block stores literals (block 8 of `bootsamsung.qmg` has `c1 = block_size - 4`).

The image is split into 16x16 macroblocks. Full macroblocks cover `width & ~15` columns; the remaining tail strip is handled per 16-row band.

Macroblock header:

```
if read1() == 0:        # intra
    decode 16 4x4 subblocks
else:
    if read1() == 1:    # skip
        keep the previous frame's macroblock
    else:
        if read1() == 0:            # not zero motion
            dx = read8() - 0x7f
            dy = read7() - 0x3f
            if read1() == 1:        # whole-block copy
                copy 16x16 from the previous frame at (dx, dy)
                next macroblock
        decode 16 4x4 subblocks
```

Intra subblock:

```
sel = read2()
if sel == 3:
    fill each row from the pixel immediately left of that row
else:
    predictor offset = (-1, -stride, -stride-1)[sel]
    decode 16 pixels with that predictor using the current frame
```

Inter subblock:

```
code = read3()
0, 1, 2: spatial prediction inside the current frame, offsets -1, -stride, -stride-1
3:       fill each row from the pixel immediately left of that row
4:       per-pixel delta from the previous frame at the same position
5:       keep the previous frame's subblock
6:       per-pixel delta from the previous frame at (dx, dy)
7:       copy 4x4 from the previous frame at (dx, dy)
```

Per-pixel coding for predictors:

```
if read1() == 1:
    pixel = predictor pixel
else:
    k = read3()
    if k == 7:
        pixel = next u16 from the literal pool
    else:
        idx = read_{k+1}() + (2 << k)
        pixel = (int16)(delta_table[idx] + predictor pixel)
```

Tail strip per 16-row band:

```
if read1() == 0:
    decode intra subblocks across the tail, in 4-wide groups
```

## Delta table

`delta_table` is a 513-entry `int32` table embedded in the decoder. The grammar above uses indices 2 through 255 (`k` is 0..6). Entries are RGB565 deltas, added to the predictor and truncated to 16 bits.

## Output

The decoder produces a 16-bit RGB565 framebuffer, row-major. `qmg2rgba` converts each pixel to RGBA8888:

```
r = (v >> 11) & 0x1f
g = (v >> 5)  & 0x3f
b =  v        & 0x1f
R = (r * 255 + 15) / 31
G = (g * 255 + 31) / 63
B = (b * 255 + 15) / 31
A = 255
```
