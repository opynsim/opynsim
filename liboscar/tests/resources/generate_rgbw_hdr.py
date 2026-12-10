#!/usr/bin/env python3
"""Write a 2x2 Radiance HDR (RGBE) image with red, green on the top row and blue, white on the bottom row.

This matches rgbw.png / rgbw.jpeg. The file is written byte by byte, so it does not depend on
stb or any other image library.

Usage: generate_rgbw_hdr.py OUTPUT_PATH
"""

import sys
from pathlib import Path

# RGBE: each pixel is (R mantissa, G mantissa, B mantissa, shared exponent). stb_image decodes a
# channel as (mantissa + 0.5) * 2^(exponent - 136), i.e. to the middle of the mantissa's range.
# With exponent 129, mantissa 128 therefore decodes to 1.00390625 and mantissa 0 to 0.00390625
# (1/256), not exactly 1.0 and 0.0. Because the exponent is shared, no pixel can hold an exact 0.0
# next to an exact 1.0, so tests reading this file need a tolerance of at least 1/256.
RED = bytes([128, 0, 0, 129])
GREEN = bytes([0, 128, 0, 129])
BLUE = bytes([0, 0, 128, 129])
WHITE = bytes([128, 128, 128, 129])

WIDTH = 2
HEIGHT = 2

# Rows in file order. "-Y" in the header means the first row in the file is the top of the image.
ROWS = [
    [RED, GREEN],   # top
    [BLUE, WHITE],  # bottom
]


def main() -> None:
    if len(sys.argv) != 2:
        sys.exit(__doc__)

    header = (
        "#?RADIANCE\n"
        "FORMAT=32-bit_rle_rgbe\n"
        "\n"
        f"-Y {HEIGHT} +X {WIDTH}\n"
    ).encode("ascii")

    # Rows narrower than 8 pixels can't be run-length encoded, so they are stored as plain RGBE
    # bytes.
    pixels = b"".join(pixel for row in ROWS for pixel in row)

    Path(sys.argv[1]).write_bytes(header + pixels)


if __name__ == "__main__":
    main()
