"""Sizes of the cabinet in millimetres, as in hardware/cabinet-drawings-nl.pdf."""

from dataclasses import dataclass

import numpy as np

from geometry import X, vec

DEPTH = 420
HEIGHT = 300
BOARD = 12  # thickness of the plywood and the cheeks
FRONT_HEIGHT = 60
DECK_DEPTH = 205  # where the low front part ends and the speakers and panel start
CHAMBER_WIDTH = 176
FRAME_TOP = 54  # the loose decks of 6 mm lie on top of this
MIDDLE = (200, 600)  # space between the speaker chambers


@dataclass(frozen=True)
class Slope:
    """A slanted face that starts at the back of the deck. Points are given on its surface."""

    degrees: float
    left: float = 0.0

    @property
    def angle(self):
        return np.radians(self.degrees)

    @property
    def up(self):
        return vec(0, np.sin(self.angle), np.cos(self.angle))

    @property
    def normal(self):
        return vec(0, np.cos(self.angle), -np.sin(self.angle))

    @property
    def axes(self):
        return X, self.up, self.normal

    @property
    def origin(self):
        return vec(self.left, FRONT_HEIGHT, DECK_DEPTH)

    def point(self, across, along, lift=0.0):
        return self.origin + X * across + self.up * along + self.normal * lift


SPEAKER_FRONT = Slope(65)
PANEL = Slope(53, left=MIDDLE[0])
SPEAKER_TOP = DECK_DEPTH + (HEIGHT - FRONT_HEIGHT) / np.tan(SPEAKER_FRONT.angle)

WOOFER_ALONG_FRONT = 77
TWEETER_ALONG_FRONT = 210


@dataclass(frozen=True)
class DeckControl:
    z: float
    is_switch: bool = False

    @property
    def hole_radius(self):
        return 10.1 if self.is_switch else 4


@dataclass(frozen=True)
class Side:
    """The speaker chamber, cheek and deck on one side."""

    name: str
    outward: int  # direction along x: -1 is left, 1 is right
    chamber_left: float
    partition_left: float
    cheek_left: float
    outer_face: float
    deck: tuple
    control_x: float
    controls: tuple
    cheek_distance: float
    deck_offset: tuple

    @property
    def chamber(self):
        return self.chamber_left, self.chamber_left + CHAMBER_WIDTH

    @property
    def shift(self):
        return X * self.outward * 45

    @property
    def outward_axis(self):
        return X * self.outward

    @property
    def woofer(self):
        return SPEAKER_FRONT.point(self.chamber_left + CHAMBER_WIDTH / 2, WOOFER_ALONG_FRONT)

    @property
    def tweeter(self):
        return SPEAKER_FRONT.point(self.chamber_left + CHAMBER_WIDTH / 2, TWEETER_ALONG_FRONT)

    @property
    def radiator(self):
        return vec(self.outer_face, 100, 330)


LEFT = Side(
    "left", outward=-1, chamber_left=12, partition_left=188, cheek_left=0, outer_face=0,
    deck=(12, 124), control_x=68,
    controls=(DeckControl(55), DeckControl(105), DeckControl(155)),
    cheek_distance=330, deck_offset=(-120, 10, -185),
)
RIGHT = Side(
    "right", outward=1, chamber_left=612, partition_left=600, cheek_left=788, outer_face=800,
    deck=(676, 788), control_x=732,
    controls=(DeckControl(55), DeckControl(115, is_switch=True), DeckControl(145, is_switch=True)),
    cheek_distance=210, deck_offset=(70, -10, -175),
)
SIDES = (LEFT, RIGHT)


@dataclass(frozen=True)
class Knob:
    across: float
    along: float
    radius: float

    @property
    def is_on_encoder_board(self):
        return self.radius == ENCODER_KNOB_RADIUS


ENCODER_KNOB_RADIUS = 6.5
ENCODER_PITCH = 19.05
CUTOFF = Knob(200, 150, 22)
KNOBS = (
    *(Knob(across, along, 9) for across in (38, 98, 302, 362) for along in (62, 106, 150, 194, 238)),
    *(Knob(across, along, 12) for across, along in ((140, 150), (260, 150), (150, 62), (200, 62), (250, 62))),
    CUTOFF,
    *(Knob(200 + (i - 1.5) * ENCODER_PITCH, 194, ENCODER_KNOB_RADIUS) for i in range(4)),
)
PANEL_LENGTH = 300.5
PANEL_THICKNESS = 5
PANEL_BOLTS = tuple((24.5 + 50 * i, along) for i in range(8) for along in (281.5, 291.5))
