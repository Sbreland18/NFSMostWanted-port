"""Draws the port's icon (original art) and writes every form of it.

    py -I tools/icon/make_icon.py

A speedometer drawn from simple geometry on a rounded asphalt-grey tile: an amber dial arc with
tick marks, a red zone at the top end and a needle in it. Nothing is taken from the game, its
publisher or any car maker (no logos, no disc art, no proprietary fonts).

Writes (all committed; re-run after changing the design):
  tools/icon/nfsmw.ico                   16, 20, 24, 32, 40, 48, 64, 128 (DIB) and 256 (PNG)
  tools/icon/nfsmw-256.png               launcher / AppImage icon and docs
  runtime/gpu/window_icon_nfsmw.inc      64x64 RGBA for SDL_SetWindowIcon
Standard library only.
"""
import math
import os
import struct
import zlib

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))

GOLD = (0xF2, 0xB8, 0x2B)
GOLD_DARK = (0xB9, 0x82, 0x12)
RED = (0xE0, 0x2F, 0x24)
CREAM = (0xFF, 0xF1, 0xD6)

TILE_RADIUS = 0.18


def rounded_rect(x, y, x0, y0, x1, y1, r):
    cx = min(max(x, x0 + r), x1 - r)
    cy = min(max(y, y0 + r), y1 - r)
    return (x - cx) ** 2 + (y - cy) ** 2 <= r * r and x0 <= x <= x1 and y0 <= y <= y1


def circle(x, y, cx, cy, r):
    return (x - cx) ** 2 + (y - cy) ** 2 <= r * r


def ring(x, y, cx, cy, r_out, r_in):
    d = (x - cx) ** 2 + (y - cy) ** 2
    return r_in * r_in <= d <= r_out * r_out


def ellipse(x, y, cx, cy, rx, ry, angle=0.0):
    c, s = math.cos(angle), math.sin(angle)
    dx, dy = x - cx, y - cy
    u, v = dx * c + dy * s, -dx * s + dy * c
    return (u / rx) ** 2 + (v / ry) ** 2 <= 1.0


def polygon(x, y, pts):
    inside = False
    j = len(pts) - 1
    for i in range(len(pts)):
        xi, yi = pts[i]
        xj, yj = pts[j]
        if (yi > y) != (yj > y) and x < (xj - xi) * (y - yi) / (yj - yi) + xi:
            inside = not inside
        j = i
    return inside


def tile(x, y, inner, outer):
    if not rounded_rect(x, y, 0.0, 0.0, 1.0, 1.0, TILE_RADIUS):
        return None
    t = min(1.0, math.hypot(x - 0.5, y - 0.42) / 0.75)
    return tuple(int(inner[i] + (outer[i] - inner[i]) * t) for i in range(3))


def draw_nfsmw(x, y):
    dx, dy = x - 0.5, y - 0.56
    r = math.hypot(dx, dy)
    sweep = (math.degrees(math.atan2(dx, -dy)) + 135.0) / 270.0  # 0 at lower left, 1 at lower right
    needle = math.radians(82)
    u = dx * math.sin(needle) - dy * math.cos(needle)
    v = dx * math.cos(needle) + dy * math.sin(needle)
    if r <= 0.075:
        return CREAM
    if 0.0 <= u <= 0.33 and abs(v) <= 0.034 * (1.0 - u / 0.40):
        return CREAM
    if 0.0 <= sweep <= 1.0:
        if 0.32 <= r <= 0.41:
            return RED if sweep >= 0.72 else GOLD
        if 0.24 <= r <= 0.30 and abs(sweep * 9 - round(sweep * 9)) <= 0.10:
            return GOLD_DARK
    return tile(x, y, (0x3A, 0x3F, 0x46), (0x14, 0x16, 0x1A))


ICONS = {'nfsmw': draw_nfsmw}


def render(draw, size, ss=4):
    rows = []
    for py in range(size):
        row = bytearray()
        for px in range(size):
            acc = [0, 0, 0, 0]
            for sy in range(ss):
                for sx in range(ss):
                    c = draw((px + (sx + 0.5) / ss) / size, (py + (sy + 0.5) / ss) / size)
                    if c:
                        acc[0] += c[0]; acc[1] += c[1]; acc[2] += c[2]; acc[3] += 1
            n = acc[3]
            if n:
                row += bytes((acc[0] // n, acc[1] // n, acc[2] // n, 255 * n // (ss * ss)))
            else:
                row += b'\0\0\0\0'
        rows.append(bytes(row))
    return rows


def png(rows, size):
    raw = b''.join(b'\0' + r for r in rows)

    def chunk(kind, data):
        return struct.pack('>I', len(data)) + kind + data + struct.pack('>I', zlib.crc32(kind + data) & 0xFFFFFFFF)
    return (b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', size, size, 8, 6, 0, 0, 0))
            + chunk(b'IDAT', zlib.compress(raw, 9)) + chunk(b'IEND', b''))


def dib(rows, size):
    """A classic icon entry (32-bit BGRA DIB plus AND mask), which every Windows API reads."""
    header = struct.pack('<IiiHHIIiiII', 40, size, size * 2, 1, 32, 0, 0, 0, 0, 0, 0)
    xor = b''.join(bytes(b for i in range(0, len(r), 4) for b in (r[i + 2], r[i + 1], r[i], r[i + 3])) for r in reversed(rows))
    stride = ((size + 31) // 32) * 4
    mask = b''
    for r in reversed(rows):
        bits = bytearray(stride)
        for x in range(size):
            if r[x * 4 + 3] == 0:
                bits[x // 8] |= 0x80 >> (x % 8)
        mask += bytes(bits)
    return header + xor + mask


def ico(images):
    header = struct.pack('<HHH', 0, 1, len(images))
    offset = 6 + 16 * len(images)
    entries, data = b'', b''
    for size, blob in images:
        dim = 0 if size >= 256 else size
        entries += struct.pack('<BBBBHHII', dim, dim, 0, 0, 1, 32, len(blob), offset + len(data))
        data += blob
    return header + entries + data



def write_inc(path, game, rows):
    pixels = b''.join(rows)
    lines = [f'// Generated by tools/icon/make_icon.py: the {game} window icon, 64x64 RGBA (row-major, top first).',
             '// Original art; regenerate rather than edit.',
             'static constexpr int kWindowIconSize = 64;',
             'static constexpr unsigned char kWindowIconPixels[64 * 64 * 4] = {']
    for i in range(0, len(pixels), 24):
        lines.append('    ' + ','.join(str(b) for b in pixels[i:i + 24]) + ',')
    lines.append('};')
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(lines) + '\n')


def main():
    sizes = [16, 20, 24, 32, 40, 48, 64, 128, 256]
    for name, draw in ICONS.items():
        rendered = {s: render(draw, s) for s in sizes}
        pngs = [(s, png(rendered[s], s)) for s in sizes]
        # PNG only for 256 (as Windows' own icons do); DIB below, for older readers such as GDI+.
        entries = [(s, blob if s >= 256 else dib(rendered[s], s)) for s, blob in pngs]
        with open(os.path.join(HERE, f'{name}.ico'), 'wb') as f:
            f.write(ico(entries))
        with open(os.path.join(HERE, f'{name}-256.png'), 'wb') as f:
            f.write(dict(pngs)[256])
        write_inc(os.path.join(REPO, 'runtime', 'gpu', f'window_icon_{name}.inc'), name, rendered[64])
        print('wrote', name)


if __name__ == '__main__':
    main()
