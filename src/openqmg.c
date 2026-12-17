#ifndef _WIN32
#define _POSIX_C_SOURCE 200809L
#endif
#include <ctype.h>
#include <errno.h>
#include <signal.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#include <process.h>
#else
#include <sys/wait.h>
#include <unistd.h>
#endif

#define QMG_HEADER_SIZE 32u

#ifdef _WIN32
typedef intptr_t qmg_pid_t;
#else
typedef pid_t qmg_pid_t;
#endif

static const int32_t delta_table[513] = {
    0, 0, -32, 32, -1, -2080, -2048, -33,
    1, 2048, 33, 2080, 2113, -2113, -2081, 2081,
    -2112, -65, 65, -64, 2145, 2112, 31, 2146,
    -31, -2145, 64, -2049, -2016, 2114, 4226, 2016,
    -2146, 2049, 4193, 4194, 2047, -4226, -4193, -2047,
    -2114, -4161, 34, 2178, -4128, -4160, 2015, 4161,
    2079, 4259, 66, 4225, -4194, -2079, -2015, -2178,
    -97, 4258, 4160, -66, 4227, 4128, -4259, -4225,
    -34, -4258, 2, 97, -2144, 6339, -4227, 2082,
    -98, -4096, 2144, -6339, -4192, 2177, -4129, 1983,
    -2177, 98, -2, 6307, 4291, 2179, 6372, 4192,
    2147, 4096, 6306, -6372, -2082, 4129, 4162, 6340,
    -4291, 6371, -1983, -6307, 6273, -6340, -6208, 6338,
    -6306, -2179, 4260, 1984, -2017, 4292, -130, 63,
    -1984, -6241, 8452, -96, -63, 6305, -6273, -4162,
    -2147, 6274, 4257, -6371, 4195, -6240, -6176, -2111,
    6241, 2211, 6208, -6338, 2111, -4095, -8452, -2210,
    96, 8485, 2017, 4095, -4257, -6274, -4127, -6404,
    4290, 2210, 35, 6240, -4292, -4290, 67, -4064,
    -2211, 1951, 4127, -8485, -4260, -30, -2014, 8420,
    30, 2115, -6209, 8419, 130, -8453, -4195, 6404,
    -129, 6176, -6305, 99, -4224, 8453, 6405, -8451,
    8484, -8420, 8451, 4224, -8419, -6405, 1982, 10565,
    -8484, -4063, 4064, -6373, -4097, -1982, 8386, 1950,
    -2046, 4063, 8418, 6370, -6272, 2014, 6272, -8288,
    8385, -67, 2212, 4324, 6337, -8256, 4159, 3,
    -8518, -131, 6209, -6144, 8353, -4159, -99, -2176,
    6373, 4323, 4228, 129, 10598, -35, 2243, 6308,
    -8486, -162, -8321, 6275, -8517, 8517, -10565, -2115,
    8387, 6403, 1918, 2180, -1951, -6370, 4097, -6308,
    131, -10566, 2046, 8450, -8320, 8321, 2176, -8386,
    10566, -6403, 8518, -4324, -8289, -8418, -6337, -6242,
    8354, -10598, -6275, 8486, -8353, 10465, -10533, -3,
    -8387, -8450, 2244, 6144, -2209, 2050, -163, 36,
    6242, -2143, 10597, -10597, -4323, 8288, 10564, -12678,
    10532, -6437, -6175, -2078, -8483, -6177, 2209, 2078,
    10531, -1950, 6304, -10564, 8483, -8224, -2243, 8256,
    -8354, 8320, -10532, -4228, -10599, -2050, -10531, 10533,
    8417, -2180, -1981, 12678, -6143, -10336, -10499, 6437,
    -4031, -2212, 68, -4191, 4031, 6175, 8516, -36,
    1919, 4, 4325, 10466, 4289, 8352, 10433, -6341,
    6207, 10499, -8421, 8550, -6207, 10631, -2013, -68,
    12545, -4256, -6436, -6304, 8289, 162, 8421, -10368,
    6143, -10630, -10631, -4289, 6177, 4293, 10498, -8385,
    -12711, 10596, -12677, 4130, 1952, -12645, -2242, 12711,
    -8352, 10630, 10497, 4191, 6341, 4256, -4130, -12710,
    -8257, -12679, 163, 10599, 8384, 100, -4293, -14791,
    2242, 12710, 1886, 12645, 8224, -4032, 2148, -12744,
    -8516, -10500, -6112, 4163, -2244, 6436, -1952, 12677,
    -8550, 2143, 4322, 10500, -12646, -10369, 12644, -10304,
    -29, -195, -6438, -6111, -1949, -4325, 6438, -10563,
    -10400, -10401, -8549, 12679, 12712, -6402, -4094, 6369,
    10530, 132, -10663, -4062, 4356, 10563, -8454, -14823,
    -12712, -4322, 8322, 8388, 14791, -4357, -10596, -69,
    2083, 12577, -10498, -10629, 10432, 12744, 29, 10401,
    -12644, -61361, 12675, -2148, -100, 6239, 4261, 10434,
    10368, -2045, -8388, -8322, 12646, 4032, 10629, -14824,
    -95, -8223, -6406, -14758, 62, 10336, 6402, -161,
    164, 12513, 14790, 6111, -12416, -128, -37, -10466,
    12676, 10467, 128, 1885, 4357, -12743, 37, 10400,
    -16904, -12709, -6239, 12578, -10467, -4, -62, 8482,
    -4223, 6435, 12643, 12709, -44428, 12611, 1949, -2083,
    -10433, -4030, 14823, 8454, -8519, -4356, -194, 69,
    6336, -132, -12676, -12612, -2175, -16900, -14790, -8192,
    -4126,
};

struct qmg_info {
    uint16_t version;
    uint16_t width;
    uint16_t height;
    uint16_t frames;
    uint16_t fps;
    uint16_t flags;
};

struct bit_reader {
    const uint8_t *base;
    size_t bitpos;
    size_t limit;
};

struct side_stream {
    const uint8_t *data;
    size_t pos;
    size_t size;
};

static uint16_t le16(const uint8_t *p) {
    return (uint16_t)(p[0] | (p[1] << 8));
}

static uint32_t le32(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static int br_bit(struct bit_reader *br, uint32_t *out) {
    if (br->bitpos >= br->limit)
        return -1;
    size_t p = br->bitpos++;
    *out = (uint32_t)((br->base[p >> 3] >> (7 - (p & 7))) & 1);
    return 0;
}

static int br_bits(struct bit_reader *br, unsigned n, uint32_t *out) {
    uint32_t v = 0;
    for (unsigned i = 0; i < n; i++) {
        uint32_t b;
        if (br_bit(br, &b) != 0)
            return -1;
        v = (v << 1) | b;
    }
    *out = v;
    return 0;
}

static int side_u16(struct side_stream *s, uint16_t *out) {
    if (s->pos + 2 > s->size)
        return -1;
    *out = le16(s->data + s->pos);
    s->pos += 2;
    return 0;
}

static int fill_left(uint16_t *px, ptrdiff_t base, ptrdiff_t stride,
                     unsigned rows, unsigned cols) {
    if (base < 1)
        return -1;
    for (unsigned r = 0; r < rows; r++) {
        uint16_t v = px[base + (ptrdiff_t)r * stride - 1];
        for (unsigned c = 0; c < cols; c++)
            px[base + (ptrdiff_t)r * stride + c] = v;
    }
    return 0;
}

static int copy_rect(uint16_t *dst, const uint16_t *src, unsigned x,
                     unsigned y, int dx, int dy, unsigned stride,
                     unsigned width, unsigned height, ptrdiff_t total) {
    for (unsigned r = 0; r < height; r++) {
        ptrdiff_t sy = (ptrdiff_t)(y + r) + dy;
        ptrdiff_t sx = (ptrdiff_t)x + dx;
        ptrdiff_t dp = (ptrdiff_t)(y + r) * stride + x;
        ptrdiff_t sp = sy * stride + sx;
        if (sy < 0 || sx < 0 || (unsigned)sx + width > stride ||
            dp < 0 || dp + (ptrdiff_t)width > total ||
            sp < 0 || sp + (ptrdiff_t)width > total)
            return -1;
        memcpy(dst + dp, src + sp, width * 2);
    }
    return 0;
}

static int decode_4x4(struct bit_reader *br, struct side_stream *side,
                      const uint16_t *src, uint16_t *dst, ptrdiff_t base,
                      ptrdiff_t stride, ptrdiff_t off, ptrdiff_t total) {
    for (unsigned i = 0; i < 16; i++) {
        ptrdiff_t p = base + (ptrdiff_t)(i >> 2) * stride + (i & 3);
        uint32_t flag;
        if (br_bit(br, &flag) != 0)
            return -1;
        if (flag) {
            if (p + off < 0 || p + off >= total)
                return -1;
            dst[p] = src[p + off];
            continue;
        }
        uint32_t code;
        if (br_bits(br, 3, &code) != 0)
            return -1;
        if (code == 7) {
            uint16_t v;
            if (side_u16(side, &v) != 0)
                return -1;
            dst[p] = v;
        } else {
            uint32_t bits;
            if (br_bits(br, code + 1, &bits) != 0)
                return -1;
            uint32_t idx = bits + (2u << code);
            if (p + off < 0 || p + off >= total)
                return -1;
            dst[p] = (uint16_t)(delta_table[idx] + src[p + off]);
        }
    }
    return 0;
}

static int decode_ani(const uint8_t *qmg, size_t qmg_size, size_t offset,
                      unsigned width, unsigned height, const uint16_t *prev,
                      uint16_t *dst) {
    const uint8_t *block = qmg + offset;
    uint32_t bs = le32(block + 12);
    uint32_t c1 = le32(block + 24);
    if (c1 < QMG_HEADER_SIZE || c1 > bs)
        return -1;

    memcpy(dst, prev, (size_t)width * height * sizeof(uint16_t));

    struct bit_reader br = {block, (size_t)QMG_HEADER_SIZE * 8,
                            (size_t)c1 * 8};
    struct side_stream side = {qmg, offset + (size_t)c1, qmg_size};
    ptrdiff_t stride = width;
    ptrdiff_t total = (ptrdiff_t)width * height;
    unsigned full_width = width & ~15u;
    unsigned tail_width = width - full_width;

    for (unsigned y0 = 0; y0 < height; y0 += 16) {
        for (unsigned x0 = 0; x0 < full_width; x0 += 16) {
            uint32_t flag;
            if (br_bit(&br, &flag) != 0)
                return -1;
            if (flag == 0) {
                for (unsigned sy = 0; sy < 16; sy += 4) {
                    for (unsigned sx = 0; sx < 16; sx += 4) {
                        uint32_t sel;
                        if (br_bits(&br, 2, &sel) != 0)
                            return -1;
                        ptrdiff_t base = (ptrdiff_t)((y0 + sy) * stride +
                                                     x0 + sx);
                        if (sel == 3) {
                            if (fill_left(dst, base, stride, 4, 4) != 0)
                                return -1;
                        } else {
                            ptrdiff_t off = sel == 0 ? -1 :
                                            sel == 1 ? -stride : -stride - 1;
                            if (decode_4x4(&br, &side, dst, dst, base,
                                           stride, off, total) != 0)
                                return -1;
                        }
                    }
                }
                continue;
            }

            uint32_t skip;
            if (br_bit(&br, &skip) != 0)
                return -1;
            if (skip)
                continue;

            int dx = 0;
            int dy = 0;
            uint32_t zero_mv;
            if (br_bit(&br, &zero_mv) != 0)
                return -1;
            if (zero_mv == 0) {
                uint32_t ux, uy, whole;
                if (br_bits(&br, 8, &ux) != 0 ||
                    br_bits(&br, 7, &uy) != 0)
                    return -1;
                dx = (int)ux - 0x7f;
                dy = (int)uy - 0x3f;
                if (br_bit(&br, &whole) != 0)
                    return -1;
                if (whole) {
                    if (copy_rect(dst, prev, x0, y0, dx, dy, width,
                                  16, 16, total) != 0)
                        return -1;
                    continue;
                }
            }

            ptrdiff_t motion = (ptrdiff_t)dx + (ptrdiff_t)dy * stride;
            for (unsigned sy = 0; sy < 16; sy += 4) {
                for (unsigned sx = 0; sx < 16; sx += 4) {
                    uint32_t code;
                    if (br_bits(&br, 3, &code) != 0)
                        return -1;
                    ptrdiff_t base = (ptrdiff_t)((y0 + sy) * stride +
                                                 x0 + sx);
                    if (code <= 2) {
                        ptrdiff_t off = code == 0 ? -1 :
                                        code == 1 ? -stride : -stride - 1;
                        if (decode_4x4(&br, &side, dst, dst, base, stride,
                                       off, total) != 0)
                            return -1;
                    } else if (code == 3) {
                        if (fill_left(dst, base, stride, 4, 4) != 0)
                            return -1;
                    } else if (code == 5) {
                        /* dst already holds the previous frame */
                    } else if (code == 7) {
                        if (copy_rect(dst, prev, x0 + sx, y0 + sy, dx, dy,
                                      width, 4, 4, total) != 0)
                            return -1;
                    } else {
                        ptrdiff_t off = code == 6 ? motion : 0;
                        if (decode_4x4(&br, &side, prev, dst, base, stride,
                                       off, total) != 0)
                            return -1;
                    }
                }
            }
        }

        if (tail_width) {
            uint32_t flag;
            if (br_bit(&br, &flag) != 0)
                return -1;
            if (flag == 0) {
                unsigned cols = tail_width & ~3u;
                for (unsigned sy = 0; sy < 16; sy += 4) {
                    for (unsigned sx = 0; sx < cols; sx += 4) {
                        uint32_t sel;
                        if (br_bits(&br, 2, &sel) != 0)
                            return -1;
                        ptrdiff_t base = (ptrdiff_t)((y0 + sy) * stride +
                                                     full_width + sx);
                        if (sel == 3) {
                            if (fill_left(dst, base, stride, 4, 4) != 0)
                                return -1;
                        } else {
                            ptrdiff_t off = sel == 0 ? -1 :
                                            sel == 1 ? -stride : -stride - 1;
                            if (decode_4x4(&br, &side, dst, dst, base,
                                           stride, off, total) != 0)
                                return -1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

static int decode_a9ll(const uint8_t *qmg, size_t qmg_size, size_t offset,
                       unsigned width, unsigned height, uint16_t *dst) {
    if ((width & 3u) || (height & 3u))
        return -1;

    const uint8_t *block = qmg + offset;
    uint32_t bs = le32(block + 12);
    uint32_t c1 = le32(block + 24);
    uint32_t c2 = le32(block + 28);
    if (c1 < QMG_HEADER_SIZE || c1 > bs || c2 < c1 || c2 > bs ||
        offset + (size_t)bs > qmg_size)
        return -1;

    struct bit_reader control = {block, (size_t)QMG_HEADER_SIZE * 8,
                                 (size_t)c1 * 8};
    struct bit_reader codes = {block, (size_t)c1 * 8, (size_t)c2 * 8};
    struct side_stream side = {qmg, offset + (size_t)c2,
                               offset + (size_t)bs};
    ptrdiff_t stride = width;
    ptrdiff_t total = (ptrdiff_t)width * height;

    for (unsigned y = 0; y < height; y += 4) {
        for (unsigned x = 0; x < width; x += 4) {
            uint32_t code;
            if (br_bits(&control, 2, &code) != 0)
                return -1;

            if (code == 4) {
                for (unsigned r = 0; r < 4; r++) {
                    for (unsigned c = 0; c < 4; c++) {
                        uint16_t v;
                        if (side_u16(&side, &v) != 0)
                            return -1;
                        dst[(y + r) * stride + x + c] = v;
                    }
                }
                continue;
            }
            if (code == 3) {
                if (fill_left(dst, (ptrdiff_t)(y * stride + x), stride,
                              4, 4) != 0)
                    return -1;
                continue;
            }

            uint16_t bitmap;
            if (side_u16(&side, &bitmap) != 0)
                return -1;
            ptrdiff_t off = code == 0 ? -1 :
                            code == 1 ? -stride : -stride - 1;
            for (unsigned r = 0; r < 4; r++) {
                for (unsigned c = 0; c < 4; c++) {
                    ptrdiff_t p = (ptrdiff_t)((y + r) * stride + x + c);
                    if ((bitmap >> (r * 4 + c)) & 1) {
                        if (p + off < 0 || p + off >= total)
                            return -1;
                        dst[p] = dst[p + off];
                        continue;
                    }
                    uint32_t k;
                    if (br_bits(&codes, 3, &k) != 0)
                        return -1;
                    if (k == 7) {
                        uint16_t v;
                        if (side_u16(&side, &v) != 0)
                            return -1;
                        dst[p] = v;
                    } else {
                        uint32_t bits;
                        if (br_bits(&control, k + 1, &bits) != 0)
                            return -1;
                        uint32_t idx = bits + (2u << k);
                        if (p + off < 0 || p + off >= total)
                            return -1;
                        dst[p] = (uint16_t)(delta_table[idx] + dst[p + off]);
                    }
                }
            }
        }
    }
    return 0;
}

static uint8_t *read_file(const char *path, size_t *size_out) {
    FILE *f = fopen(path, "rb");
    if (!f) {
        fprintf(stderr, "openqmg: %s: %s\n", path, strerror(errno));
        return NULL;
    }
    if (fseek(f, 0, SEEK_END) != 0) {
        fclose(f);
        return NULL;
    }
    long len = ftell(f);
    if (len < 0 || fseek(f, 0, SEEK_SET) != 0) {
        fclose(f);
        return NULL;
    }
    uint8_t *data = malloc((size_t)len ? (size_t)len : 1);
    if (!data) {
        fclose(f);
        return NULL;
    }
    if ((size_t)len && fread(data, 1, (size_t)len, f) != (size_t)len) {
        free(data);
        fclose(f);
        return NULL;
    }
    fclose(f);
    *size_out = (size_t)len;
    return data;
}

static int parse_qmg(const uint8_t *data, size_t size, struct qmg_info *info) {
    if (size < QMG_HEADER_SIZE || data[0] != 'Q' || data[1] != 'M')
        return -1;

    info->version = le16(data + 2);
    info->width = le16(data + 6);
    info->height = le16(data + 8);
    info->frames = le16(data + 16);
    info->fps = le16(data + 20);
    info->flags = le16(data + 22);
    if (!info->width || !info->height || !info->frames)
        return -1;

    size_t offset = 0;
    for (uint16_t i = 0; i < info->frames; i++) {
        if (offset + QMG_HEADER_SIZE > size)
            return -1;
        if (data[offset] != 'Q' || data[offset + 1] != 'M')
            return -1;
        uint32_t block = le32(data + offset + 12);
        if (block < QMG_HEADER_SIZE || offset + block > size)
            return -1;
        offset += block;
    }
    return offset == size ? 0 : -1;
}

static int emit_frame(FILE *out, const uint16_t *px, size_t count) {
    uint8_t buf[16384];
    size_t done = 0;
    while (done < count) {
        size_t chunk = count - done;
        if (chunk > sizeof(buf) / 4)
            chunk = sizeof(buf) / 4;
        for (size_t i = 0; i < chunk; i++) {
            uint16_t v = px[done + i];
            uint32_t r = (v >> 11) & 0x1f;
            uint32_t g = (v >> 5) & 0x3f;
            uint32_t b = v & 0x1f;
            buf[i * 4 + 0] = (uint8_t)((r * 255 + 15) / 31);
            buf[i * 4 + 1] = (uint8_t)((g * 255 + 31) / 63);
            buf[i * 4 + 2] = (uint8_t)((b * 255 + 15) / 31);
            buf[i * 4 + 3] = 255;
        }
        if (fwrite(buf, 4, chunk, out) != chunk)
            return -1;
        done += chunk;
    }
    return 0;
}

static int ends_with_ci(const char *s, const char *suffix) {
    size_t n = strlen(s);
    size_t m = strlen(suffix);
    if (n < m)
        return 0;
    for (size_t i = 0; i < m; i++) {
        if (tolower((unsigned char)s[n - m + i]) !=
            tolower((unsigned char)suffix[i]))
            return 0;
    }
    return 1;
}

static int qmg_wait(qmg_pid_t pid, int *exit_code) {
#ifdef _WIN32
    int status = 0;
    if (_cwait(&status, pid, 0) < 0)
        return -1;
    *exit_code = status;
    return 0;
#else
    int status = 0;
    if (waitpid(pid, &status, 0) < 0)
        return -1;
    *exit_code = WIFEXITED(status) ? WEXITSTATUS(status) : -1;
    return 0;
#endif
}

static FILE *qmg_spawn_stdin(char *const argv[], qmg_pid_t *pid_out) {
#ifdef _WIN32
    int fds[2];
    if (_pipe(fds, 65536, _O_BINARY) != 0) {
        fprintf(stderr, "openqmg: pipe: %s\n", strerror(errno));
        return NULL;
    }
    int saved = _dup(_fileno(stdin));
    if (saved < 0) {
        fprintf(stderr, "openqmg: dup: %s\n", strerror(errno));
        _close(fds[0]);
        _close(fds[1]);
        return NULL;
    }
    if (_dup2(fds[0], _fileno(stdin)) < 0) {
        fprintf(stderr, "openqmg: dup2: %s\n", strerror(errno));
        _close(saved);
        _close(fds[0]);
        _close(fds[1]);
        return NULL;
    }
    _close(fds[0]);
    qmg_pid_t pid = _spawnvp(_P_NOWAIT, argv[0], (const char *const *)argv);
    int spawn_err = errno;
    _dup2(saved, _fileno(stdin));
    _close(saved);
    if (pid < 0) {
        _close(fds[1]);
        fprintf(stderr, "openqmg: %s: %s\n", argv[0], strerror(spawn_err));
        return NULL;
    }
    FILE *fp = _fdopen(fds[1], "wb");
    if (!fp) {
        int err = errno;
        _close(fds[1]);
        int exit_code;
        qmg_wait(pid, &exit_code);
        fprintf(stderr, "openqmg: fdopen: %s\n", strerror(err));
        return NULL;
    }
    *pid_out = pid;
    return fp;
#else
    int fds[2];
    if (pipe(fds) != 0) {
        fprintf(stderr, "openqmg: pipe: %s\n", strerror(errno));
        return NULL;
    }
    qmg_pid_t pid = fork();
    if (pid < 0) {
        fprintf(stderr, "openqmg: fork: %s\n", strerror(errno));
        close(fds[0]);
        close(fds[1]);
        return NULL;
    }
    if (pid == 0) {
        close(fds[1]);
        if (fds[0] != STDIN_FILENO) {
            if (dup2(fds[0], STDIN_FILENO) < 0)
                _exit(127);
            close(fds[0]);
        }
        execvp(argv[0], argv);
        fprintf(stderr, "openqmg: %s: %s\n", argv[0], strerror(errno));
        _exit(127);
    }
    close(fds[0]);
    FILE *fp = fdopen(fds[1], "wb");
    if (!fp) {
        int err = errno;
        close(fds[1]);
        int exit_code;
        qmg_wait(pid, &exit_code);
        fprintf(stderr, "openqmg: fdopen: %s\n", strerror(err));
        return NULL;
    }
    *pid_out = pid;
    return fp;
#endif
}

static FILE *qmg_spawn_stdout(char *const argv[], qmg_pid_t *pid_out) {
#ifdef _WIN32
    int fds[2];
    if (_pipe(fds, 65536, _O_BINARY) != 0) {
        fprintf(stderr, "openqmg: pipe: %s\n", strerror(errno));
        return NULL;
    }
    int saved = _dup(_fileno(stdout));
    if (saved < 0) {
        fprintf(stderr, "openqmg: dup: %s\n", strerror(errno));
        _close(fds[0]);
        _close(fds[1]);
        return NULL;
    }
    if (_dup2(fds[1], _fileno(stdout)) < 0) {
        fprintf(stderr, "openqmg: dup2: %s\n", strerror(errno));
        _close(saved);
        _close(fds[0]);
        _close(fds[1]);
        return NULL;
    }
    _close(fds[1]);
    qmg_pid_t pid = _spawnvp(_P_NOWAIT, argv[0], (const char *const *)argv);
    int spawn_err = errno;
    _dup2(saved, _fileno(stdout));
    _close(saved);
    if (pid < 0) {
        _close(fds[0]);
        fprintf(stderr, "openqmg: %s: %s\n", argv[0], strerror(spawn_err));
        return NULL;
    }
    FILE *fp = _fdopen(fds[0], "rb");
    if (!fp) {
        int err = errno;
        _close(fds[0]);
        int exit_code;
        qmg_wait(pid, &exit_code);
        fprintf(stderr, "openqmg: fdopen: %s\n", strerror(err));
        return NULL;
    }
    *pid_out = pid;
    return fp;
#else
    int fds[2];
    if (pipe(fds) != 0) {
        fprintf(stderr, "openqmg: pipe: %s\n", strerror(errno));
        return NULL;
    }
    qmg_pid_t pid = fork();
    if (pid < 0) {
        fprintf(stderr, "openqmg: fork: %s\n", strerror(errno));
        close(fds[0]);
        close(fds[1]);
        return NULL;
    }
    if (pid == 0) {
        close(fds[0]);
        if (fds[1] != STDOUT_FILENO) {
            if (dup2(fds[1], STDOUT_FILENO) < 0)
                _exit(127);
            close(fds[1]);
        }
        execvp(argv[0], argv);
        fprintf(stderr, "openqmg: %s: %s\n", argv[0], strerror(errno));
        _exit(127);
    }
    close(fds[1]);
    FILE *fp = fdopen(fds[0], "rb");
    if (!fp) {
        int err = errno;
        close(fds[0]);
        int exit_code;
        qmg_wait(pid, &exit_code);
        fprintf(stderr, "openqmg: fdopen: %s\n", strerror(err));
        return NULL;
    }
    *pid_out = pid;
    return fp;
#endif
}

enum video_codec {
    CODEC_H264,
    CODEC_H265,
};

static FILE *open_ffmpeg(const char *path, const struct qmg_info *info,
                         enum video_codec codec, int crf, qmg_pid_t *pid_out) {
    char size[32];
    char fps[16];
    char crf_str[16];
    snprintf(size, sizeof(size), "%ux%u", info->width, info->height);
    snprintf(fps, sizeof(fps), "%u", info->fps);
    snprintf(crf_str, sizeof(crf_str), "%d", crf);
    char *argv[32];
    int n = 0;
    argv[n++] = "ffmpeg";
    argv[n++] = "-y";
    argv[n++] = "-hide_banner";
    argv[n++] = "-loglevel";
    argv[n++] = "error";
    argv[n++] = "-f";
    argv[n++] = "rawvideo";
    argv[n++] = "-pix_fmt";
    argv[n++] = "rgba";
    argv[n++] = "-s";
    argv[n++] = size;
    argv[n++] = "-r";
    argv[n++] = fps;
    argv[n++] = "-i";
    argv[n++] = "-";
    argv[n++] = "-c:v";
    if (codec == CODEC_H265) {
        argv[n++] = "libx265";
        argv[n++] = "-crf";
        argv[n++] = crf_str;
        argv[n++] = "-x265-params";
        argv[n++] = "log-level=error";
        argv[n++] = "-pix_fmt";
        argv[n++] = "yuv420p";
        argv[n++] = "-tag:v";
        argv[n++] = "hvc1";
    } else {
        argv[n++] = "libx264";
        argv[n++] = "-crf";
        argv[n++] = crf_str;
        argv[n++] = "-pix_fmt";
        argv[n++] = "yuv420p";
    }
    argv[n++] = "-movflags";
    argv[n++] = "+faststart";
    argv[n++] = (char *)path;
    argv[n] = NULL;
    return qmg_spawn_stdin(argv, pid_out);
}

struct buffer {
    uint8_t *data;
    size_t len;
    size_t cap;
};

struct bit_writer {
    struct buffer *buf;
    size_t nbits;
};

static int buf_reserve(struct buffer *b, size_t extra) {
    if (b->len + extra <= b->cap)
        return 0;
    size_t cap = b->cap ? b->cap : 4096;
    while (cap < b->len + extra) {
        if (cap > SIZE_MAX / 2)
            return -1;
        cap *= 2;
    }
    uint8_t *p = realloc(b->data, cap);
    if (!p)
        return -1;
    b->data = p;
    b->cap = cap;
    return 0;
}

static int buf_put(struct buffer *b, const void *p, size_t n) {
    if (buf_reserve(b, n) != 0)
        return -1;
    memcpy(b->data + b->len, p, n);
    b->len += n;
    return 0;
}

static int buf_zero(struct buffer *b, size_t n) {
    if (buf_reserve(b, n) != 0)
        return -1;
    memset(b->data + b->len, 0, n);
    b->len += n;
    return 0;
}

static int buf_u16(struct buffer *b, uint16_t v) {
    uint8_t p[2] = { (uint8_t)v, (uint8_t)(v >> 8) };
    return buf_put(b, p, sizeof(p));
}

static int buf_align(struct buffer *b, size_t align) {
    size_t pad = (align - (b->len % align)) % align;
    return pad ? buf_zero(b, pad) : 0;
}

static int bw_bit(struct bit_writer *w, unsigned bit) {
    if ((w->nbits & 7) == 0) {
        if (buf_zero(w->buf, 1) != 0)
            return -1;
    }
    if (bit)
        w->buf->data[w->buf->len - 1] |= (uint8_t)(1u << (7 - (w->nbits & 7)));
    w->nbits++;
    return 0;
}

static int bw_bits(struct bit_writer *w, unsigned v, unsigned n) {
    for (unsigned i = n; i-- > 0;) {
        if (bw_bit(w, (v >> i) & 1) != 0)
            return -1;
    }
    return 0;
}

static void put16(uint8_t *p, uint16_t v) {
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
}

static void put32(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
    p[3] = (uint8_t)(v >> 24);
}

static int write_block(FILE *out, uint16_t width, uint16_t height,
                       uint16_t frames, uint16_t index, uint16_t fps,
                       uint32_t c1, uint32_t c2, const struct buffer *s1,
                       const struct buffer *s2, const struct buffer *s3) {
    uint64_t bs64 = 32u + (uint64_t)s1->len + s2->len + s3->len;
    if (bs64 > UINT32_MAX)
        return -1;

    uint8_t hdr[32] = { 0 };
    hdr[0] = 'Q';
    hdr[1] = 'M';
    put16(hdr + 2, 11);
    put32(hdr + 4, 0x80u | ((uint32_t)width << 16));
    put16(hdr + 8, height);
    put32(hdr + 12, (uint32_t)bs64);
    put16(hdr + 16, frames);
    put16(hdr + 18, index);
    put16(hdr + 20, fps);
    put32(hdr + 24, c1);
    put32(hdr + 28, c2);

    if (fwrite(hdr, 1, sizeof(hdr), out) != sizeof(hdr))
        return -1;
    if (s1->len && fwrite(s1->data, 1, s1->len, out) != s1->len)
        return -1;
    if (s2->len && fwrite(s2->data, 1, s2->len, out) != s2->len)
        return -1;
    if (s3->len && fwrite(s3->data, 1, s3->len, out) != s3->len)
        return -1;
    return 0;
}

static int encode_frame0(FILE *out, uint16_t width, uint16_t height,
                         uint16_t frames, uint16_t index, uint16_t fps,
                         const uint16_t *px) {
    struct buffer control = { 0 };
    struct buffer codes = { 0 };
    struct buffer side = { 0 };
    struct bit_writer cw = { &control, 0 };
    struct bit_writer kw = { &codes, 0 };
    int rc = -1;

    for (unsigned y = 0; y < height; y += 4) {
        for (unsigned x = 0; x < width; x += 4) {
            if (bw_bits(&cw, 0, 2) != 0)
                goto done;
            for (unsigned i = 0; i < 16; i++) {
                if (bw_bits(&kw, 7, 3) != 0)
                    goto done;
            }
            if (buf_u16(&side, 0) != 0)
                goto done;
            for (unsigned r = 0; r < 4; r++) {
                for (unsigned c = 0; c < 4; c++) {
                    if (buf_u16(&side, px[(y + r) * width + x + c]) != 0)
                        goto done;
                }
            }
        }
    }

    if (buf_align(&control, 4) != 0 || buf_align(&codes, 4) != 0)
        goto done;

    uint32_t c1 = 32u + (uint32_t)control.len;
    uint32_t c2 = c1 + (uint32_t)codes.len;
    rc = write_block(out, width, height, frames, index, fps, c1, c2,
                     &control, &codes, &side);
done:
    free(control.data);
    free(codes.data);
    free(side.data);
    return rc;
}

static int encode_inter(FILE *out, uint16_t width, uint16_t height,
                        uint16_t frames, uint16_t index, uint16_t fps,
                        const uint16_t *px, const uint16_t *prev) {
    struct buffer bits = { 0 };
    struct buffer literals = { 0 };
    struct bit_writer bw = { &bits, 0 };
    unsigned full_width = width & ~15u;
    unsigned tail_width = width - full_width;
    int rc = -1;

    for (unsigned y0 = 0; y0 < height; y0 += 16) {
        for (unsigned x0 = 0; x0 < full_width; x0 += 16) {
            if (bw_bits(&bw, 1, 1) != 0 ||
                bw_bits(&bw, 0, 1) != 0 ||
                bw_bits(&bw, 1, 1) != 0)
                goto done;
            for (unsigned sy = 0; sy < 16; sy += 4) {
                for (unsigned sx = 0; sx < 16; sx += 4) {
                    if (bw_bits(&bw, 4, 3) != 0)
                        goto done;
                    for (unsigned r = 0; r < 4; r++) {
                        for (unsigned c = 0; c < 4; c++) {
                            size_t p = (size_t)(y0 + sy + r) * width +
                                       x0 + sx + c;
                            if (px[p] == prev[p]) {
                                if (bw_bits(&bw, 1, 1) != 0)
                                    goto done;
                            } else {
                                if (bw_bits(&bw, 0, 1) != 0 ||
                                    bw_bits(&bw, 7, 3) != 0 ||
                                    buf_u16(&literals, px[p]) != 0)
                                    goto done;
                            }
                        }
                    }
                }
            }
        }

        if (tail_width) {
            if (bw_bits(&bw, 0, 1) != 0)
                goto done;
            for (unsigned sy = 0; sy < 16; sy += 4) {
                for (unsigned sx = 0; sx < tail_width; sx += 4) {
                    if (bw_bits(&bw, 0, 2) != 0)
                        goto done;
                    for (unsigned r = 0; r < 4; r++) {
                        for (unsigned c = 0; c < 4; c++) {
                            size_t p = (size_t)(y0 + sy + r) * width +
                                       full_width + sx + c;
                            if (bw_bits(&bw, 0, 1) != 0 ||
                                bw_bits(&bw, 7, 3) != 0 ||
                                buf_u16(&literals, px[p]) != 0)
                                goto done;
                        }
                    }
                }
            }
        }
    }

    if (buf_align(&bits, 4) != 0)
        goto done;

    uint32_t c1 = 32u + (uint32_t)bits.len;
    rc = write_block(out, width, height, frames, index, fps, c1, 0,
                     &bits, &literals, &(struct buffer){ 0 });
done:
    free(bits.data);
    free(literals.data);
    return rc;
}

static uint16_t rgba_to_565(const uint8_t *p) {
    uint32_t r = ((uint32_t)p[0] * 31u + 127u) / 255u;
    uint32_t g = ((uint32_t)p[1] * 63u + 127u) / 255u;
    uint32_t b = ((uint32_t)p[2] * 31u + 127u) / 255u;
    return (uint16_t)((r << 11) | (g << 5) | b);
}


static int parse_u16_arg(const char *s, unsigned long max, unsigned long *out) {
    char *end = NULL;
    errno = 0;
    unsigned long v = strtoul(s, &end, 10);
    if (errno != 0 || !end || *end || v == 0 || v > max)
        return -1;
    *out = v;
    return 0;
}

static int probe_video(const char *path, uint16_t *width, uint16_t *height,
                       uint16_t *fps) {
    char *argv[] = {
        "ffprobe", "-v", "error", "-select_streams", "v:0",
        "-show_entries", "stream=width,height,r_frame_rate",
        "-of", "default=nw=1:nk=1", (char *)path, NULL,
    };
    qmg_pid_t pid;
    FILE *fp = qmg_spawn_stdout(argv, &pid);
    if (!fp)
        return -1;
    char lines[3][64] = { { 0 } };
    int got = 0;
    while (got < 3 && fgets(lines[got], sizeof lines[got], fp))
        got++;
    fclose(fp);
    int exit_code;
    if (qmg_wait(pid, &exit_code) != 0 || exit_code != 0 || got < 3)
        return -1;

    for (int i = 0; i < 3; i++) {
        char *nl = strchr(lines[i], '\n');
        if (nl)
            *nl = '\0';
    }
    unsigned long w, h;
    if (parse_u16_arg(lines[0], 65535, &w) != 0 ||
        parse_u16_arg(lines[1], 65535, &h) != 0)
        return -1;
    char *slash = strchr(lines[2], '/');
    if (!slash)
        return -1;
    *slash = '\0';
    unsigned long num, den;
    if (parse_u16_arg(lines[2], 1000000, &num) != 0 ||
        parse_u16_arg(slash + 1, 1000000, &den) != 0)
        return -1;
    unsigned long long rounded = ((unsigned long long)num + den / 2) / den;
    if (rounded == 0 || rounded > 65535)
        return -1;
    *width = (uint16_t)w;
    *height = (uint16_t)h;
    *fps = (uint16_t)rounded;
    return 0;
}

static FILE *open_ffmpeg_input(const char *path, uint16_t width,
                               uint16_t height, uint16_t fps,
                               qmg_pid_t *pid_out) {
    char size[32];
    char fps_str[16];
    snprintf(size, sizeof(size), "%ux%u", width, height);
    snprintf(fps_str, sizeof(fps_str), "%u", fps);
    char *argv[] = {
        "ffmpeg", "-v", "error", "-i", (char *)path, "-an",
        "-f", "rawvideo", "-pix_fmt", "rgba", "-s", size, "-r",
        fps_str, "-", NULL,
    };
    return qmg_spawn_stdout(argv, pid_out);
}

static int encode_stream(FILE *in, const char *out_path, uint16_t width,
                         uint16_t height, uint16_t fps) {
    FILE *out = fopen(out_path, "wb");
    if (!out) {
        fprintf(stderr, "openqmg: %s: %s\n", out_path, strerror(errno));
        return 1;
    }

    size_t pixels = (size_t)width * height;
    size_t frame_bytes = pixels * 4;
    uint8_t *rgba = malloc(frame_bytes);
    uint16_t *cur = malloc(pixels * sizeof(uint16_t));
    uint16_t *prev = malloc(pixels * sizeof(uint16_t));
    long *offsets = NULL;
    size_t offset_count = 0;
    size_t offset_cap = 0;
    uint32_t frame_count = 0;
    int rc = 1;

    if (!rgba || !cur || !prev) {
        fprintf(stderr, "openqmg: out of memory\n");
        goto done;
    }

    for (;;) {
        size_t got = fread(rgba, 1, frame_bytes, in);
        if (got == 0) {
            if (ferror(in)) {
                fprintf(stderr, "openqmg: read failed\n");
                goto done;
            }
            break;
        }
        if (got != frame_bytes) {
            fprintf(stderr, "openqmg: input ends in the middle of a frame\n");
            goto done;
        }
        if (frame_count == 65535) {
            fprintf(stderr, "openqmg: too many frames\n");
            goto done;
        }

        for (size_t i = 0; i < pixels; i++)
            cur[i] = rgba_to_565(rgba + i * 4);

        long off = ftell(out);
        if (off < 0) {
            fprintf(stderr, "openqmg: %s: %s\n", out_path, strerror(errno));
            goto done;
        }
        if (offset_count == offset_cap) {
            size_t cap = offset_cap ? offset_cap * 2 : 64;
            long *p = realloc(offsets, cap * sizeof(long));
            if (!p) {
                fprintf(stderr, "openqmg: out of memory\n");
                goto done;
            }
            offsets = p;
            offset_cap = cap;
        }
        offsets[offset_count++] = off;

        int err;
        if (frame_count == 0)
            err = encode_frame0(out, width, height, 0, 1, fps, cur);
        else
            err = encode_inter(out, width, height, 0,
                               (uint16_t)(frame_count + 1), fps, cur, prev);
        if (err != 0) {
            fprintf(stderr, "openqmg: failed to encode frame %u\n",
                    frame_count);
            goto done;
        }

        uint16_t *t = prev;
        prev = cur;
        cur = t;
        frame_count++;
    }

    if (frame_count == 0) {
        fprintf(stderr, "openqmg: no frames in input\n");
        goto done;
    }

    uint8_t count_bytes[2];
    put16(count_bytes, (uint16_t)frame_count);
    for (size_t i = 0; i < offset_count; i++) {
        if (fseek(out, offsets[i] + 16, SEEK_SET) != 0 ||
            fwrite(count_bytes, 1, 2, out) != 2) {
            fprintf(stderr, "openqmg: %s: %s\n", out_path, strerror(errno));
            goto done;
        }
    }
    if (fflush(out) != 0 || ferror(out)) {
        fprintf(stderr, "openqmg: %s: %s\n", out_path, strerror(errno));
        goto done;
    }
    rc = 0;

done:
    free(rgba);
    free(cur);
    free(prev);
    free(offsets);
    if (fclose(out) != 0)
        rc = 1;
    return rc;
}

struct cli_options {
    int info_only;
    enum video_codec codec;
    int crf;
    int codec_set;
    int crf_set;
    int width_set;
    int height_set;
    int fps_set;
    uint16_t width;
    uint16_t height;
    uint16_t fps;
    const char *input;
    const char *output;
};

static int run_encode_mode(const struct cli_options *opt) {
    if (opt->codec_set)
        fprintf(stderr,
                "openqmg: warning: --codec: This flag is for decode only.\n");
    if (opt->crf_set)
        fprintf(stderr,
                "openqmg: warning: --crf: This flag is for decode only.\n");

    uint16_t width, height, fps;
    if (opt->width_set || opt->height_set || opt->fps_set) {
        if (!opt->width_set || !opt->height_set || !opt->fps_set) {
            fprintf(stderr,
                    "openqmg: raw RGBA input requires --width, --height, and --fps\n");
            return 2;
        }
        width = opt->width;
        height = opt->height;
        fps = opt->fps;
        if ((width & 3u) || (height & 15u)) {
            fprintf(stderr,
                    "openqmg: width must be a multiple of 4 and height a multiple of 16\n");
            return 2;
        }
        FILE *in = stdin;
        if (strcmp(opt->input, "-") != 0) {
            in = fopen(opt->input, "rb");
            if (!in) {
                fprintf(stderr, "openqmg: %s: %s\n", opt->input,
                        strerror(errno));
                return 1;
            }
        }
        int rc = encode_stream(in, opt->output, width, height, fps);
        if (in != stdin && fclose(in) != 0 && rc == 0)
            rc = 1;
        return rc;
    }

    if (strcmp(opt->input, "-") == 0 || ends_with_ci(opt->input, ".rgba") ||
        ends_with_ci(opt->input, ".raw")) {
        fprintf(stderr,
                "openqmg: raw RGBA input requires --width, --height, and --fps\n");
        return 2;
    }

    if (probe_video(opt->input, &width, &height, &fps) != 0) {
        fprintf(stderr, "openqmg: %s: failed to probe video\n", opt->input);
        return 1;
    }
    if ((width & 3u) || (height & 15u)) {
        fprintf(stderr,
                "openqmg: width must be a multiple of 4 and height a multiple of 16\n");
        return 2;
    }

    qmg_pid_t child = -1;
    FILE *in = open_ffmpeg_input(opt->input, width, height, fps, &child);
    if (!in)
        return 1;
    int rc = encode_stream(in, opt->output, width, height, fps);
    if (fclose(in) != 0 && rc == 0)
        rc = 1;
    int exit_code;
    if (qmg_wait(child, &exit_code) != 0) {
        fprintf(stderr, "openqmg: wait: %s\n", strerror(errno));
        rc = 1;
    } else if (exit_code != 0) {
        fprintf(stderr, "openqmg: ffmpeg failed\n");
        rc = 1;
    }
    return rc;
}

static int run_decode_mode(const struct cli_options *opt) {
    const char *path = opt->input;
    const char *output_path = opt->output;
    size_t qmg_size = 0;
    uint8_t *qmg = read_file(path, &qmg_size);
    if (!qmg)
        return 1;

    struct qmg_info info;
    if (parse_qmg(qmg, qmg_size, &info) != 0) {
        fprintf(stderr, "openqmg: %s: not a valid QMG file\n", path);
        free(qmg);
        return 1;
    }

    if (opt->info_only) {
        printf("file: %s\n", path);
        printf("size: %zu\n", qmg_size);
        printf("version: %u\n", info.version);
        printf("width: %u\n", info.width);
        printf("height: %u\n", info.height);
        printf("frames: %u\n", info.frames);
        printf("fps: %u\n", info.fps);
        printf("flags: 0x%04x\n", info.flags);
        free(qmg);
        return 0;
    }

    size_t pixels = (size_t)info.width * info.height;
    uint16_t *frame[2] = {
        malloc(pixels * sizeof(uint16_t)),
        malloc(pixels * sizeof(uint16_t)),
    };
    if (!frame[0] || !frame[1]) {
        fprintf(stderr, "openqmg: out of memory\n");
        free(frame[0]);
        free(frame[1]);
        free(qmg);
        return 1;
    }

    FILE *out = stdout;
    qmg_pid_t child = -1;
    int close_out = 0;
    if (output_path && strcmp(output_path, "-") != 0) {
        if (ends_with_ci(output_path, ".mp4")) {
            out = open_ffmpeg(output_path, &info, opt->codec, opt->crf,
                              &child);
            if (!out) {
                free(frame[0]);
                free(frame[1]);
                free(qmg);
                return 1;
            }
            close_out = 1;
        } else if (ends_with_ci(output_path, ".rgba") ||
                   ends_with_ci(output_path, ".raw")) {
            out = fopen(output_path, "wb");
            if (!out) {
                fprintf(stderr, "openqmg: %s: %s\n", output_path,
                        strerror(errno));
                free(frame[0]);
                free(frame[1]);
                free(qmg);
                return 1;
            }
            close_out = 1;
        } else {
            fprintf(stderr, "openqmg: unsupported output format: %s\n",
                    output_path);
            free(frame[0]);
            free(frame[1]);
            free(qmg);
            return 2;
        }
    }

    size_t offset = 0;
    int rc = 0;
    for (uint16_t i = 0; i < info.frames; i++) {
        uint32_t bs = le32(qmg + offset + 12);
        uint16_t *dst = frame[i & 1];
        int err;
        if (i == 0)
            err = decode_a9ll(qmg, qmg_size, offset, info.width,
                              info.height, dst);
        else
            err = decode_ani(qmg, qmg_size, offset, info.width,
                             info.height, frame[(i - 1) & 1], dst);
        if (err != 0) {
            fprintf(stderr, "openqmg: failed to decode frame %u\n", i);
            rc = 1;
            break;
        }
        if (emit_frame(out, dst, pixels) != 0) {
            if (out != stdout || errno != EPIPE) {
                if (child < 0)
                    fprintf(stderr, "openqmg: write failed\n");
                rc = 1;
            }
            break;
        }
        offset += bs;
    }

    free(frame[0]);
    free(frame[1]);
    free(qmg);

    if (close_out && fclose(out) != 0 && rc == 0) {
        fprintf(stderr, "openqmg: write failed\n");
        rc = 1;
    }
    if (child > 0) {
        int exit_code;
        if (qmg_wait(child, &exit_code) != 0) {
            fprintf(stderr, "openqmg: wait: %s\n", strerror(errno));
            rc = 1;
        } else if (exit_code != 0) {
            fprintf(stderr, "openqmg: ffmpeg failed\n");
            rc = 1;
        }
    }
    return rc;
}

static void usage(const char *argv0) {
    fprintf(stderr,
            "usage: %s [OPTIONS] INPUT OUTPUT\n"
            "       %s [OPTIONS] INPUT.qmg\n"
            "\n"
            "Converts between Samsung QMG animations and raw RGBA/H.264/H.265 video.\n"
            "\n"
            "decode:\n"
            "  %s input.qmg output.mp4   H.264/H.265 via ffmpeg\n"
            "  %s input.qmg output.rgba  raw RGBA8888\n"
            "  %s input.qmg              raw RGBA8888 on stdout\n"
            "\n"
            "encode:\n"
            "  %s input.mp4 output.qmg   video via ffmpeg\n"
            "  %s --width W --height H --fps F input.rgba output.qmg\n"
            "\n"
            "options:\n"
            "  --info             Show QMG info\n"
            "  --codec h264|h265  Decode .mp4 codec (default h264)\n"
            "  --crf N            Decode .mp4 compression 0..51 (default 23)\n"
            "  --width N          Raw input width\n"
            "  --height N         Raw input height\n"
            "  --fps N            Raw input fps\n",
            argv0, argv0, argv0, argv0, argv0, argv0, argv0);
}

int main(int argc, char **argv) {
#ifdef _WIN32
    _setmode(_fileno(stdin), _O_BINARY);
    _setmode(_fileno(stdout), _O_BINARY);
#else
    signal(SIGPIPE, SIG_IGN);
#endif

    struct cli_options opt = {
        .codec = CODEC_H264,
        .crf = 23,
    };
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--info") == 0 || strcmp(argv[i], "-i") == 0) {
            opt.info_only = 1;
        } else if (strcmp(argv[i], "--help") == 0 ||
                   strcmp(argv[i], "-h") == 0) {
            usage(argv[0]);
            return 0;
        } else if (strcmp(argv[i], "--codec") == 0 ||
                   strcmp(argv[i], "-c") == 0) {
            if (++i >= argc) {
                usage(argv[0]);
                return 2;
            }
            if (strcmp(argv[i], "h264") == 0 ||
                strcmp(argv[i], "libx264") == 0) {
                opt.codec = CODEC_H264;
            } else if (strcmp(argv[i], "h265") == 0 ||
                       strcmp(argv[i], "hevc") == 0 ||
                       strcmp(argv[i], "libx265") == 0) {
                opt.codec = CODEC_H265;
            } else {
                fprintf(stderr, "openqmg: unknown codec: %s\n", argv[i]);
                return 2;
            }
            opt.codec_set = 1;
        } else if (strcmp(argv[i], "--crf") == 0 ||
                   strcmp(argv[i], "--compression") == 0) {
            if (++i >= argc) {
                usage(argv[0]);
                return 2;
            }
            char *end = NULL;
            errno = 0;
            long v = strtol(argv[i], &end, 10);
            if (errno != 0 || !end || *end || v < 0 || v > 51) {
                fprintf(stderr, "openqmg: invalid CRF: %s\n", argv[i]);
                return 2;
            }
            opt.crf = (int)v;
            opt.crf_set = 1;
        } else if (strcmp(argv[i], "--width") == 0) {
            if (++i >= argc) {
                usage(argv[0]);
                return 2;
            }
            unsigned long v;
            if (parse_u16_arg(argv[i], 65535, &v) != 0) {
                fprintf(stderr, "openqmg: invalid width: %s\n", argv[i]);
                return 2;
            }
            opt.width = (uint16_t)v;
            opt.width_set = 1;
        } else if (strcmp(argv[i], "--height") == 0) {
            if (++i >= argc) {
                usage(argv[0]);
                return 2;
            }
            unsigned long v;
            if (parse_u16_arg(argv[i], 65535, &v) != 0) {
                fprintf(stderr, "openqmg: invalid height: %s\n", argv[i]);
                return 2;
            }
            opt.height = (uint16_t)v;
            opt.height_set = 1;
        } else if (strcmp(argv[i], "--fps") == 0) {
            if (++i >= argc) {
                usage(argv[0]);
                return 2;
            }
            unsigned long v;
            if (parse_u16_arg(argv[i], 65535, &v) != 0) {
                fprintf(stderr, "openqmg: invalid fps: %s\n", argv[i]);
                return 2;
            }
            opt.fps = (uint16_t)v;
            opt.fps_set = 1;
        } else if (!opt.input) {
            opt.input = argv[i];
        } else if (!opt.output) {
            opt.output = argv[i];
        } else {
            usage(argv[0]);
            return 2;
        }
    }
    if (!opt.input) {
        usage(argv[0]);
        return 2;
    }
    if (!opt.info_only && opt.output && ends_with_ci(opt.output, ".qmg"))
        return run_encode_mode(&opt);
    return run_decode_mode(&opt);
}
