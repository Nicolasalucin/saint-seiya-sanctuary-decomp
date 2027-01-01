#!/usr/bin/env python3
"""Arma src/online/serif.inc: las letras con serifa de la franja de la musica (Art::strip).

    python tools/run/serif_letters.py CrimsonPro[wght].ttf

La fuente es Crimson Pro (SIL Open Font License 1.1, src/online/serif-OFL.txt): https://github.com/Fonthausen/CrimsonPro. Se angostan
para que se parezcan a las del cartel del escenario; la nota musical se dibuja aca. No sale nada del juego. Pide Pillow y numpy.
"""
from __future__ import annotations

import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFont

OUT = Path(__file__).resolve().parents[2] / "src" / "online" / "serif.inc"
ORDER = (" !\"'()*+,-./0123456789:;?ABCDEFGHIJKLMNOPQRSTUVWXYZ[]abcdefghijklmnopqrstuvwxyz"
         "¡°º¿ÁÀÂÃÄÇÈÉÊËÌÍÎÏÑÒÓÔÕÖÙÚÛÜßàáâãäçèéêëìíîïñòóôõöùúûü—…→&%#♪")
HIGH, WEIGHT, NARROW, FINE = 48, 600, 0.62, 4  # filas por letra; grosor; cuanto se angosta; puntos por fila al dibujar


def note() -> Image.Image:
    """La nota musical: cabeza inclinada, palo y corchete."""
    k = FINE
    image = Image.new("L", (26 * k, HIGH * k), 0)
    draw = ImageDraw.Draw(image)
    head = Image.new("L", (16 * k, 12 * k), 0)
    ImageDraw.Draw(head).ellipse((1 * k, 2 * k, 14 * k, 10 * k), fill=255)
    head = head.rotate(22, Image.BICUBIC)
    image.paste(255, (1 * k, 28 * k), head)
    draw.rectangle((12.2 * k, 8 * k, 14.4 * k, 33 * k), fill=255)
    flag = [(12.2, 6), (15, 11), (21, 16), (23, 22), (20.5, 28), (21.4, 22), (18, 18.5), (12.2, 16)]
    draw.polygon([(x * k, y * k) for x, y in flag], fill=255)
    return image


def letters(font_file: str) -> list[tuple[int, int, float, np.ndarray]]:
    """De cada letra: columnas hasta el dibujo, ancho, avance y tinta (0 a 7)."""
    font = ImageFont.truetype(font_file, 46 * FINE)
    font.set_variation_by_axes([WEIGHT])
    out = []
    for ch in ORDER:
        if ch == "♪":
            image, wide = note(), 26 * FINE * 1.0
        else:
            wide = font.getlength(ch)
            image = Image.new("L", (int(wide) + 40 * FINE, HIGH * FINE), 0)
            ImageDraw.Draw(image).text((4 * FINE, -4 * FINE), ch, font=font, fill=255)
            image = image.crop((0, 0, int(wide) + 8 * FINE, HIGH * FINE))
            image = image.resize((max(1, round(image.width * NARROW)), image.height), Image.LANCZOS)
            wide *= NARROW
        small = np.asarray(image.resize((max(1, round(image.width / FINE)), HIGH), Image.LANCZOS)).astype(int)
        ink = np.clip((small * 7 + 127) // 255, 0, 7)
        columns = np.nonzero(ink.any(0))[0]
        first, last = (int(columns[0]), int(columns[-1]) + 1) if len(columns) else (0, 0)
        out.append((first - (round(4 * NARROW) if ch != "♪" else 1), last - first, round(wide / FINE * 8) / 8, ink[:, first:last]))
    return out


def packed(ink: np.ndarray) -> str:
    """Por filas, un caracter cada hasta ocho puntos iguales; sin comillas ni barra invertida."""
    dots, out, i = ink.reshape(-1), "", 0
    while i < len(dots):
        run = 1
        while run < 8 and i + run < len(dots) and dots[i + run] == dots[i]:
            run += 1
        n = int(dots[i]) * 8 + run - 1
        out += chr(35 + n) if 35 + n < 92 else chr(36 + n)
        i += run
    return out


def table(all_letters: list[tuple[int, int, float, np.ndarray]]) -> str:
    text, rows, row = "", [], ""
    for left, width, following, ink in all_letters:
        piece = f"{{{left}, {width}, {round(following * 8)}, {len(text)}}}, "
        if len(row) + len(piece) > 150:
            rows.append("    " + row.rstrip())
            row = ""
        row += piece
        text += packed(ink)
    rows.append("    " + row.rstrip())
    order = ORDER.replace('"', '\\"')
    lines = [
        "// Las letras con serifa de la franja de la musica (Art::strip). Archivo generado por tools/run/serif_letters.py desde Crimson Pro, de The Crimson Pro Project Authors,",
        "// con licencia SIL Open Font License 1.1 (src/online/serif-OFL.txt); la nota musical es propia. No tiene nada del juego.",
        f"constexpr int kSerifHigh = {HIGH};  // filas de cada letra",
        f'constexpr std::u32string_view kSerifOrder = U"{order}";',
        "struct SerifGlyph {",
        "    std::int8_t left;    // columnas entre el lugar de la letra y su dibujo",
        "    std::uint8_t width;  // columnas del dibujo",
        "    std::uint16_t next;  // octavos de columna hasta la letra que sigue",
        "    std::uint32_t at;    // su comienzo en kSerifInk",
        "};",
        "constexpr SerifGlyph kSerif[] = {", *rows, "};",
        "// Por filas, un caracter cada hasta 8 puntos iguales: (codigo - 35, o - 36 pasado el 91) = tinta (0 a 7) * 8 + cuantos - 1.",
        "constexpr std::string_view kSerifInk =",
    ]
    parts = [text[i:i + 150] for i in range(0, len(text), 150)]
    lines += [f'    "{p}"' + (";" if i + 1 == len(parts) else "") for i, p in enumerate(parts)]
    return "\n".join(lines) + "\n"


def main() -> int:
    if len(sys.argv) != 2:
        print(__doc__)
        return 2
    OUT.write_bytes(table(letters(sys.argv[1])).encode("utf-8"))
    print(OUT, OUT.stat().st_size, "bytes")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
