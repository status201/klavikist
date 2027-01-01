#!/usr/bin/env python3
"""Draws the exploded view of the cabinet. How to use it: specs/recipes/redraw-the-exploded-view.md"""

import argparse
from pathlib import Path

import numpy as np
from PIL import Image

import annotations
import cabinet
from pencil import Pencil, find_gaps, find_outlines
from renderer import Camera, render, unit
from sheet import Sheet

REPOSITORY = Path(__file__).resolve().parents[2]
DEFAULT_OUTPUT = REPOSITORY / "docs/images/exploded-view.jpg"
OUTPUT_SIZE = (2400, 2600)
CAMERA = Camera(width=3600, height=3900, scale=2.0, center=(1800, 2640), target=(400, 100, 210))


def draw(camera):
    assembly = cabinet.build()
    layers = render(assembly, camera)

    sheet = Sheet(camera, layers.depth)
    annotations.add_axes(sheet, assembly)
    annotations.add_labels(sheet, assembly)
    annotations.add_title(sheet)
    annotations.add_frame(sheet)

    pencil = Pencil(camera.width, camera.height)
    shading_mask, outline_mask = find_gaps(layers)
    shading = pencil.shade(layers, unit(camera.light)) * shading_mask
    outlines = find_outlines(layers, assembly) * outline_mask
    return Image.fromarray(pencil.draw(shading, np.maximum(sheet.lines, outlines * 0.9), sheet.text))


def main():
    parser = argparse.ArgumentParser(description="Draws the exploded view of the cabinet.")
    parser.add_argument("--output", type=Path, default=DEFAULT_OUTPUT, help="image to write (default: %(default)s)")
    output = parser.parse_args().output
    image = draw(CAMERA).resize(OUTPUT_SIZE, Image.Resampling.LANCZOS)
    image.save(output, quality=84, optimize=True, progressive=True)
    print(f"Saved {output}")


if __name__ == "__main__":
    main()
