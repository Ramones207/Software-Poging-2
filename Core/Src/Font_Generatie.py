import sys
from PIL import Image, ImageDraw, ImageFont

S = 4  # supersampling

def glyph(path, ch, fpx, W, H):
    font = ImageFont.truetype(path, fpx * S)
    asc, desc = font.getmetrics()
    base = round(H * 0.8)                      # basislijn op 80% van de hoogte
    img = Image.new("L", (W * S * 2, asc + desc + H * S), 0)
    d = ImageDraw.Draw(img)
    d.text((0, 0), ch, font=font, fill=255)
    y0 = asc - base * S
    rows = []
    for y in range(H):
        b = 0
        for x in range(W):
            cnt = 0
            for dy in range(S):
                for dx in range(S):
                    yy = y0 + y * S + dy
                    xx = x * S + dx
                    if 0 <= yy < img.height and img.getpixel((xx, yy)) > 127:
                        cnt += 1
            if cnt >= S * S // 3:
                b |= 1 << x                    # LSB = links
        rows.append(b)
    return rows

def show(rows, W):
    return ["".join("#" if r & (1 << x) else "." for x in range(W)) for r in rows]

def preview(path, fpx, W, H, text="Test"):
    g = [show(glyph(path, c, fpx, W, H), W) for c in text]
    print(f"--- fontgrootte {fpx}, {W}x{H} ---")
    for y in range(H):
        print(" ".join(x[y] for x in g))

def emit(path, fpx, W, H, name="font_custom"):
    t = "uint8_t" if W <= 8 else "uint16_t"
    print("#pragma once")
    print("#include <stdint.h>")
    print()
    print(f"static const {t} {name}[128][{H}] = {{")
    digits = 2 if W <= 8 else 4
    for c in range(128):
        rows = [0] * H if (c < 32 or c == 127) else glyph(path, chr(c), fpx, W, H)
        data = ", ".join(f"0x{b:0{digits}X}" for b in rows)
        print(f"    {{ {data}}}{',' if c < 127 else ''}   // U+{c:04X}")
    print("};")

if __name__ == "__main__":
    path = sys.argv[1]
    W = int(sys.argv[2]) if len(sys.argv) > 2 else 16
    H = int(sys.argv[3]) if len(sys.argv) > 3 else 16
    if len(sys.argv) <= 4:                     # voorbeelden
        for fpx in (W - 4, W - 2, W, W + 2):
            preview(path, fpx, W, H)
    else:                                      # volledige array
        emit(path, int(sys.argv[4]), W, H)