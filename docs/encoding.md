# Encoding model

`openqmg` reads video via ffmpeg, or raw RGBA8888 frames from stdin or a file, and writes a QMG animation. Alpha is ignored. RGB is quantized to RGB565 by rounding each channel to its nearest 5- or 6-bit value.

Input dimensions must be a multiple of 4 wide and 16 high, matching the decoder limits for frame 0 and 16x16 macroblocks.

## Output blocks

Every frame is written as a block with `c1` and `c2` set to the payload offsets used by the decoder.

- Frame 0 uses the `_A9LL` layout. Every 4x4 tile selects predictor 0, has a zero bitmap, and stores each pixel as a `k = 7` literal. The control and code streams are padded to 4 bytes.
- Frames 1..N-1 use the `_ani` layout. Every full 16x16 macroblock is inter-coded with zero motion. Each 4x4 subblock uses code 4: unchanged pixels are one flag bit, changed pixels are a `k = 7` literal. The width tail uses intra subblocks with literal pixels. Literals are stored after the bitstream at `c1`.

The block header frame count is patched once the input ends, because the frame count is not known until then.

## Round-trip

Decoding an encoded QMG reproduces the RGB565-quantized input exactly: each output pixel equals the RGBA expansion of the quantized input. The encoder does not use delta-table predictors, so its output does not depend on the decoder replacement tables.

## Limits

- Width must be divisible by 4.
- Height must be divisible by 16.
- At most 65535 frames.
- No alpha channel is stored in QMG.
