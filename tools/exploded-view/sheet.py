"""Lines and handwriting on top of the objects."""

from itertools import pairwise
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFont

FONT = Path(__file__).with_name("fonts") / "architects-daughter.woff"
TITLE_SIZE, DETAIL_SIZE = 60, 42
STRONG, NORMAL, LIGHT, FAINT = 235, 200, 170, 120  # graphite, 0..255


def find_font(size):
    return ImageFont.truetype(str(FONT), size)


class Sheet:
    def __init__(self, camera, depth):
        self.camera, self.depth = camera, depth
        size = (camera.width, camera.height)
        self.line_image, self.text_image = Image.new("L", size, 0), Image.new("L", size, 0)
        self.line_canvas, self.text_canvas = ImageDraw.Draw(self.line_image), ImageDraw.Draw(self.text_image)

    @property
    def lines(self):
        return np.array(self.line_image, np.float32) / 255

    @property
    def text(self):
        return np.array(self.text_image, np.float32) / 255

    def line(self, start, end, strength=LIGHT, overshoot=0):
        start, end = np.array(start, float), np.array(end, float)
        direction = (end - start) / np.linalg.norm(end - start)
        points = [tuple(start - direction * overshoot), tuple(end + direction * overshoot)]
        self.line_canvas.line(points, fill=strength, width=3)

    def dot(self, center, radius, strength):
        x, y = center
        self.line_canvas.ellipse([x - radius, y - radius, x + radius, y + radius], fill=strength)

    def write(self, position, text, size, strength=STRONG):
        self.text_canvas.text(position, text, font=find_font(size), fill=strength)

    def frame(self, margin):
        left, top, right, bottom = margin, margin, self.camera.width - margin, self.camera.height - margin
        corners = [(left, top), (right, top), (right, bottom), (left, bottom)]
        for start, end in pairwise([*corners, corners[0]]):
            self.line(start, end, FAINT, overshoot=18)

    def axis(self, *points, strength=150):
        """Dash-dot line through points in space, hidden behind the parts in front of it."""
        step = 2  # pixels
        drawn = 0.0
        for start, end in pairwise(points):
            (start, start_depth), (end, end_depth) = self.camera.project(start), self.camera.project(end)
            length = np.linalg.norm(end - start)
            count = max(int(length / step), 1)
            for fraction in (np.arange(count) + 0.5) / count:
                position = start + (end - start) * fraction
                depth = start_depth + (end_depth - start_depth) * fraction
                if is_in_dash(drawn + length * fraction) and self.is_visible(position, depth):
                    self.dot(position, 1, strength)
            drawn += length

    def is_visible(self, position, depth):
        x, y = (int(value) for value in position)
        on_sheet = 0 <= x < self.camera.width and 0 <= y < self.camera.height
        return on_sheet and self.depth[y, x] > depth - 2

    def label(self, point, position, title, details=(), leader="left"):
        """Names a point in space. The leader starts at the left or right side of the text."""
        x, y = position
        widths = [find_font(TITLE_SIZE).getlength(title), *(find_font(DETAIL_SIZE).getlength(line) for line in details)]
        outward = -1 if leader == "left" else 1
        start = np.array((x - 18 if leader == "left" else x + max(widths) + 18, y + TITLE_SIZE * 0.62))
        elbow = start + (45 * outward, 0)
        target, _ = self.camera.project(point)
        self.line(start, elbow)
        self.line(elbow, target)
        self.dot(target, 8, STRONG)
        self.write(position, title, TITLE_SIZE)
        for i, line in enumerate(details):
            self.write((x, y + TITLE_SIZE * 1.22 + i * 52), line, DETAIL_SIZE, NORMAL)


def is_in_dash(distance):
    phase = distance % 46
    return phase < 28 or 35 < phase < 39
