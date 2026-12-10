# openQMG

Pure C23 decoder for Samsung QMG/Qmage animations. Writes raw RGBA8888 frames to stdout.

## Build

```
make
```

## Use

```
./qmg2rgba --info input.qmg
./qmg2rgba input.qmg | ffmpeg -f rawvideo -pix_fmt rgba -s 1080x1920 -r 15 -i - out.mp4
```

Format notes: [docs/qmg-format.md](docs/qmg-format.md). Decoding model: [docs/decoding.md](docs/decoding.md).

## License

MIT
