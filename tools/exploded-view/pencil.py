"""The look of the drawing: outlines, hatching, wobbly lines and paper."""

from functools import partial

import cv2
import numpy as np

import materials

PAPER_COLOR = np.array((243, 240, 229), np.float32)
GRAPHITE_COLOR = np.array((52, 50, 50), np.float32)
GAP_DEPTH = 45  # a part this much further away (mm) gets a white gap around the nearer one
GAP_WIDTH = 17  # pixels


class Pencil:
    def __init__(self, width, height, seed=7):
        self.width, self.height = width, height
        self.random = np.random.default_rng(seed)
        y, x = np.mgrid[0:height, 0:width]
        self.x, self.y = x.astype(np.float32), y.astype(np.float32)

    # ---- Texture

    def noise(self, cell, strength):
        """Smooth random values, with bumps about as large as a cell."""
        coarse = self.random.standard_normal((self.height // cell + 2, self.width // cell + 2)).astype(np.float32)
        return cv2.resize(coarse, (self.width, self.height), interpolation=cv2.INTER_CUBIC) * strength

    def hatching(self, degrees, gap, line_width=1.5):
        angle = np.radians(degrees)
        position = self.x * np.sin(angle) + self.y * np.cos(angle) + self.noise(40, 1.3)
        lines = np.clip(line_width - np.abs(position % gap - gap / 2), 0, 1)
        return lines * np.clip(0.75 + self.noise(25, 0.3), 0.2, 1)

    def wobble(self, image, strength, cell):
        """Moves pixels a little, as an unsteady hand does."""
        x = self.x + self.noise(cell, strength)
        y = self.y + self.noise(cell, strength)
        return cv2.remap(image.astype(np.float32), x, y, cv2.INTER_LINEAR)

    # ---- Objects

    def shade(self, layers, light):
        darkness = find_darkness(layers, light)
        is_walnut = layers.material == materials.ALL.index(materials.WALNUT)
        tone = self.hatching(45, 11) * np.clip((darkness - 0.16) * 3, 0, 1) * 0.5
        tone += self.hatching(-35, 10) * np.clip((darkness - 0.42) * 3, 0, 1) * 0.55
        tone += self.hatching(82, 7) * np.clip((darkness - 0.68) * 3, 0, 1) * 0.6
        tone += darkness * 0.2 + layers.grain * 0.28 + layers.ply * 0.22
        tone += is_walnut * self.hatching(8, 9) * 0.3
        tone += self.glints(layers) * 0.25
        return np.where(layers.is_empty, 0, tone)

    def glints(self, layers):
        """Slanted reflections on glossy material."""
        position = (self.x + self.y * 0.75) % 1000
        is_glint = np.zeros(position.shape, bool)
        for start, end in ((300, 306), (335, 339), (700, 706)):
            is_glint |= (position > start) & (position < end)
        return material_values(layers, "is_glossy") * is_glint

    # ---- Result

    def draw(self, shading, lines, text):
        """Combines layers of graphite (0..1) into a colour image on paper."""
        strokes = np.maximum(self.wobble(lines, 1.0, 45) * 0.95, self.wobble(lines, 2.1, 90) * 0.45)
        graphite = strokes + self.wobble(np.clip(shading, 0, 1), 1.0, 30) * 0.85 + self.wobble(text, 0.4, 12) * 0.95
        speckles = self.random.standard_normal((self.height, self.width)).astype(np.float32)
        speckles = cv2.GaussianBlur(speckles, (0, 0), 0.7)
        graphite = np.clip(graphite, 0, 1) * (0.92 + speckles * 0.3 + self.noise(160, 0.05))
        graphite = np.clip(graphite, 0, 1)[..., None]
        paper = PAPER_COLOR + (self.noise(3, 2.2) + self.noise(220, 2.5))[..., None]
        return np.clip(paper * (1 - graphite) + GRAPHITE_COLOR * graphite, 0, 255).astype(np.uint8)


def material_values(layers, attribute):
    """Looks up a property of the material for every pixel. Empty pixels get 0."""
    values = np.array([getattr(material, attribute) for material in materials.ALL] + [0], np.float32)
    return values[layers.material]  # index -1 is the added 0


def find_darkness(layers, light):
    brightness = np.clip(layers.normal @ np.asarray(light, np.float32), 0, 1)
    brightness = np.where(layers.shadow > 0, brightness * 0.25, brightness)
    return material_values(layers, "tone") + (1 - brightness) * material_values(layers, "shading")


def find_outlines(layers, assembly):
    """Draws a line where the part, the material, the direction or the depth changes."""
    grilles = [index for index, part in enumerate(assembly) if part.is_grille]
    is_grille = np.isin(layers.part, grilles)  # many tiny segments, whose edges must not show
    is_object = ~layers.is_empty
    outlines = np.zeros(is_object.shape, bool)
    for axis in (0, 1):
        previous = partial(np.roll, shift=1, axis=axis)
        following = partial(np.roll, shift=-1, axis=axis)
        same_surface = is_object & previous(is_object)
        outlines |= (previous(layers.material) != layers.material) | (previous(layers.part) != layers.part)
        bend = (layers.normal * previous(layers.normal)).sum(axis=-1)
        outlines |= (bend < 0.94) & same_surface & ~is_grille
        step = np.abs(previous(layers.depth) + following(layers.depth) - 2 * layers.depth)
        outlines |= (step > 2.5) & same_surface & following(is_object)
    return cv2.dilate(outlines.astype(np.uint8), np.ones((3, 3), np.uint8)).astype(np.float32)


def find_gaps(layers):
    """Masks (1 is visible) for shading and outlines, that leave parts in front free from those behind."""
    brush = cv2.getStructuringElement(cv2.MORPH_ELLIPSE, (GAP_WIDTH, GAP_WIDTH))
    in_gap = (layers.depth - cv2.erode(layers.depth, brush) > GAP_DEPTH) & ~layers.is_empty
    beside_nearer_part = layers.depth - cv2.erode(layers.depth, np.ones((3, 3), np.uint8)) > GAP_DEPTH
    rim = cv2.dilate(beside_nearer_part.astype(np.uint8), np.ones((2, 2), np.uint8)) > 0
    return (~in_gap).astype(np.float32), (~in_gap | rim).astype(np.float32)
