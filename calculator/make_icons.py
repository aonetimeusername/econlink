"""Draw the EconLink calculator icons (92x64 RGB PNG): a rising bar chart with a trend arrow and a coin."""
import struct, zlib, sys
from pathlib import Path
W, H = 92, 64
def png(pixels, path):
    raw = b"".join(b"\0" + bytes(c for px in row for c in px) for row in pixels)
    def chunk(t, d): return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d) & 0xffffffff)
    Path(path).write_bytes(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", W, H, 8, 2, 0, 0, 0))
                           + chunk(b"IDAT", zlib.compress(raw, 9)) + chunk(b"IEND", b""))
def draw(bg, axis, bar, arrow, coin, mark):
    p = [[bg] * W for _ in range(H)]
    def rect(x0, y0, x1, y1, c):
        for y in range(max(0, y0), min(H, y1 + 1)):
            for x in range(max(0, x0), min(W, x1 + 1)): p[y][x] = c
    rect(10, 6, 11, 58, axis); rect(10, 57, 66, 58, axis)              # axes
    for i, h in enumerate((12, 20, 28, 38)):                           # bars
        x = 16 + i * 12; rect(x, 56 - h, x + 7, 56, bar)
    for t in range(40):                                                # trend arrow
        x = 16 + t; y = 40 - int(t * 0.7)
        rect(x, y, x + 1, y + 1, arrow)
    rect(54, 10, 59, 11, arrow); rect(58, 10, 59, 16, arrow)
    cx, cy = 76, 44                                                    # coin with $
    for y in range(-11, 12):
        for x in range(-11, 12):
            if x * x + y * y <= 121: p[cy + y][cx + x] = coin
    rect(74, 37, 79, 38, mark); rect(73, 38, 74, 43, mark); rect(74, 43, 78, 44, mark)
    rect(78, 44, 79, 49, mark); rect(73, 49, 78, 50, mark); rect(76, 34, 76, 53, mark)
    return p
png(draw((255, 255, 255), (60, 60, 60), (70, 120, 200), (40, 160, 60), (240, 190, 40), (120, 80, 0)), sys.argv[1])
png(draw((255, 220, 120), (40, 40, 40), (40, 90, 180), (20, 130, 40), (230, 170, 0), (100, 60, 0)), sys.argv[2])
print("icons written")
