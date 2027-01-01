"""Solid shapes, and the parts they belong to.

Coordinates are in millimetres: x to the right, y up, z to the back. The origin is the left
front bottom corner of the cabinet. Shapes are always given at their place in the finished
synth; the offset of a part is what pulls it out.
"""

from dataclasses import dataclass, field
from itertools import pairwise

import numpy as np

from materials import BLACK_PLASTIC, STEEL, Material

SHAPE_MARGIN = 1.0  # added to bounding spheres, so rounding never cuts off an edge
DIAGONALS = np.pi / 4 + np.arange(4) * np.pi / 2


def vec(x, y, z):
    return np.array((x, y, z), float)


X, Y, Z = vec(1, 0, 0), vec(0, 1, 0), vec(0, 0, 1)
NO_DIRECTION = vec(0, 0, 0)


def on_circle(center, e1, e2, radius, angle):
    return center + radius * np.cos(angle) * e1 + radius * np.sin(angle) * e2


@dataclass(frozen=True)
class Hole:
    """A round hole that goes all the way through a shape."""

    origin: np.ndarray
    axis: np.ndarray
    radius: float


def screw_holes(center, e1, e2, axis, circle_radius, radius):
    return [Hole(on_circle(center, e1, e2, circle_radius, angle), axis, radius) for angle in DIAGONALS]


@dataclass(frozen=True)
class Prism:
    """Convex solid, as the planes (normal, distance) that enclose it."""

    material: Material
    planes: list
    center: np.ndarray
    bounding_radius: float
    ply_direction: np.ndarray
    holes: tuple


@dataclass(frozen=True)
class Cylinder:
    material: Material
    origin: np.ndarray
    axis: np.ndarray
    radius: float
    length: float
    holes: tuple = ()

    @property
    def center(self):
        return self.origin + self.axis * self.length / 2

    @property
    def bounding_radius(self):
        return np.hypot(self.radius, self.length / 2) + SHAPE_MARGIN


@dataclass
class Part:
    """Shapes that move together."""

    name: str
    offset: np.ndarray
    shapes: list = field(default_factory=list)
    is_grille: bool = False

    def at(self, point):
        """Where a point of the finished synth ends up in the exploded view."""
        return np.asarray(point, float) + self.offset

    def prism(self, material, outline, axes, start, end, origin=NO_DIRECTION, ply=NO_DIRECTION, holes=()):
        """Extrudes a convex outline in the plane of the first two axes along the third one."""
        e1, e2, e3 = axes
        outline = np.asarray(outline, float)
        middle = outline.mean(axis=0)
        planes = [(e3, e3 @ origin + end), (-e3, -(e3 @ origin + start))]
        for corner, following in zip(outline, np.roll(outline, -1, axis=0), strict=True):
            edge = following - corner
            outward = np.array((edge[1], -edge[0])) / np.hypot(*edge)
            if outward @ (middle - corner) > 0:
                outward = -outward
            normal = outward[0] * e1 + outward[1] * e2
            planes.append((normal, normal @ (origin + corner[0] * e1 + corner[1] * e2)))

        corners = np.array([origin + a * e1 + b * e2 + level * e3 for a, b in outline for level in (start, end)])
        center = corners.mean(axis=0)
        bounding_radius = np.linalg.norm(corners - center, axis=1).max() + SHAPE_MARGIN
        self.shapes.append(Prism(material, planes, center, bounding_radius, ply, tuple(holes)))

    def box(self, material, x, y, z, ply=NO_DIRECTION, holes=()):
        """Block between two values on each axis."""
        outline = [(x[0], y[0]), (x[1], y[0]), (x[1], y[1]), (x[0], y[1])]
        self.prism(material, outline, (X, Y, Z), *z, ply=ply, holes=holes)

    def profile(self, material, x, outline, ply=NO_DIRECTION, holes=()):
        """Side view, given as (z, y) points, extruded over the width."""
        self.prism(material, outline, (Z, Y, X), *x, ply=ply, holes=holes)

    def cylinder(self, material, origin, axis, radius, length, holes=()):
        axis = axis / np.linalg.norm(axis)
        self.shapes.append(Cylinder(material, np.asarray(origin, float), axis, radius, length, tuple(holes)))

    def washer(self, material, origin, axis, outer_radius, inner_radius, length):
        self.cylinder(material, origin, axis, outer_radius, length, [Hole(origin, axis, inner_radius)])

    def ring(self, center, e1, e2, radius, wire_radius):
        points = [on_circle(center, e1, e2, radius, angle) for angle in np.linspace(0, 2 * np.pi, 49)]
        for start, end in pairwise(points):
            overlap = 0.4  # closes the gaps between the segments
            self.cylinder(BLACK_PLASTIC, start, end - start, wire_radius, np.linalg.norm(end - start) + overlap)

    def grille(self, center, e1, e2, outer_radius, inner_radius):
        self.is_grille = True
        self.ring(center, e1, e2, outer_radius - 3, 3)
        self.ring(center, e1, e2, inner_radius, 2)
        for radius in np.arange(inner_radius - 13, 6, -13):
            self.ring(center, e1, e2, radius, 1.3)
        for angle in np.arange(4) * np.pi / 2 + np.pi / 8:
            self.cylinder(BLACK_PLASTIC, center, on_circle(NO_DIRECTION, e1, e2, 1, angle), 1.3, inner_radius)

    def screws(self, center, e1, e2, axis, circle_radius):
        length = 16
        for angle in DIAGONALS:
            head = on_circle(center, e1, e2, circle_radius, angle)
            self.cylinder(STEEL, head, axis, 3.4, 3)
            self.cylinder(STEEL, head - axis * length, axis, 1.5, length)


class Assembly:
    """All parts by name, in the order in which they were added."""

    def __init__(self):
        self.parts = {}

    def add(self, name, offset=NO_DIRECTION):
        if name in self.parts:
            raise ValueError(f"part {name!r} already exists")
        self.parts[name] = Part(name, np.asarray(offset, float))
        return self.parts[name]

    def __getitem__(self, name):
        return self.parts[name]

    def __iter__(self):
        return iter(self.parts.values())
