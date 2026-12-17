# openQMG

Pure C99 decoder and encoder for Samsung QMG/Qmage animations.

## Build

```
make
```

## Use

```
./openqmg --info input.qmg
./openqmg input.qmg out.mp4
./openqmg --codec h265 --crf 18 input.qmg out.mp4
./openqmg input.qmg out.rgba
./openqmg input.mp4 out.qmg
./openqmg --width 1080 --height 1920 --fps 15 input.rgba out.qmg
```

`.mp4` conversion uses ffmpeg. `--codec` and `--crf` apply to `.mp4` decode only.

Format notes: [docs/qmg-format.md](docs/qmg-format.md). Decoding model: [docs/decoding.md](docs/decoding.md). Encoding model: [docs/encoding.md](docs/encoding.md).

## License

MIT
