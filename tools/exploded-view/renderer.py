"""Turns an assembly into layers of pixels, with the ray caster in renderer.c."""

import os
import subprocess
import tempfile
from dataclasses import dataclass
from pathlib import Path

import numpy as np

import materials
from geometry import Cylinder

SOURCE = Path(__file__).with_name("renderer.c")
LAYER_COUNT = 9  # normal (3), depth, material, part, grain, ply, shadow
START_DISTANCE = 5000  # as in renderer.c


def unit(vector):
    return np.asarray(vector, float) / np.linalg.norm(vector)


@dataclass(frozen=True)
class Camera:
    """Looks at the synth from the right front, without perspective."""

    width: int
    height: int
    scale: float  # pixels per millimetre
    center: tuple  # pixel that shows the target
    target: tuple
    azimuth: float = 45
    elevation: float = 30
    light: tuple = (-0.35, 0.85, -0.4)

    @property
    def forward(self):
        azimuth, elevation = np.radians((self.azimuth, self.elevation))
        horizontal = np.cos(elevation)
        return -np.array((np.sin(azimuth) * horizontal, np.sin(elevation), -np.cos(azimuth) * horizontal))

    @property
    def right(self):
        return unit(np.cross((0, 1, 0), self.forward))

    @property
    def up(self):
        return np.cross(self.forward, self.right)

    def project(self, point):
        """Pixel position and depth of a point in space."""
        offset = np.asarray(point, float) - self.target
        x = self.center[0] + offset @ self.right * self.scale
        y = self.center[1] - offset @ self.up * self.scale
        return np.array((x, y)), offset @ self.forward + START_DISTANCE


@dataclass(frozen=True)
class Layers:
    normal: np.ndarray
    depth: np.ndarray
    material: np.ndarray  # index in materials.ALL, or -1
    part: np.ndarray  # index in the assembly, or -1
    grain: np.ndarray
    ply: np.ndarray
    shadow: np.ndarray

    @property
    def is_empty(self):
        return self.material < 0


def describe_shape(shape, part, part_index):
    """The numbers that readShape() in renderer.c expects, in the same order."""
    is_cylinder = isinstance(shape, Cylinder)
    ply_direction = (0, 0, 0) if is_cylinder else shape.ply_direction
    numbers = [
        is_cylinder, part_index, materials.ALL.index(shape.material), shape.material.has_grain,
        *ply_direction, *part.at(shape.center), shape.bounding_radius,
    ]
    if is_cylinder:
        numbers += [*part.at(shape.origin), *shape.axis, shape.radius, shape.length]
    else:
        numbers.append(len(shape.planes))
        for normal, distance in shape.planes:
            numbers += [*normal, distance + normal @ part.offset]
    numbers.append(len(shape.holes))
    for hole in shape.holes:
        numbers += [*part.at(hole.origin), *hole.axis, hole.radius]
    return numbers


def describe_scene(assembly, camera):
    """The numbers that readScene() in renderer.c expects, in the same order."""
    shapes = [describe_shape(shape, part, index) for index, part in enumerate(assembly) for shape in part.shapes]
    numbers = [
        camera.width, camera.height, *camera.forward, *camera.right, *camera.up, *camera.target,
        *unit(camera.light), camera.scale, *camera.center, len(assembly.parts), len(shapes),
    ]
    for part in assembly:
        numbers += [*part.offset]
    for shape in shapes:
        numbers += shape
    return " ".join(str(float(number)) for number in numbers)


def render(assembly, camera):
    with tempfile.TemporaryDirectory() as folder:
        program = Path(folder) / "renderer"
        compiler = os.environ.get("CC", "cc")
        subprocess.run([compiler, "-O3", "-std=gnu11", "-fopenmp", str(SOURCE), "-o", str(program), "-lm"], check=True)
        scene = describe_scene(assembly, camera).encode()
        output = subprocess.run([str(program)], input=scene, stdout=subprocess.PIPE, check=True).stdout
    image = np.frombuffer(output, np.float32).reshape(camera.height, camera.width, LAYER_COUNT)
    return Layers(
        normal=image[..., :3], depth=image[..., 3], material=image[..., 4].astype(int), part=image[..., 5].astype(int),
        grain=image[..., 6], ply=image[..., 7], shadow=image[..., 8],
    )
