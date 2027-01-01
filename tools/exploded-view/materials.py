"""What parts are made of, and how dark a pencil draws them."""

from dataclasses import dataclass


@dataclass(frozen=True, eq=False)  # two materials can look alike and still be different
class Material:
    tone: float  # 0 is paper, 1 is solid graphite
    shading: float = 0.3  # how much darker it gets on the side away from the light
    has_grain: bool = False
    is_glossy: bool = False


BIRCH = Material(0.05, has_grain=True)
WALNUT = Material(0.34, has_grain=True)
PLEXIGLASS = Material(0.0, shading=0.2, is_glossy=True)
IVORY_PLASTIC = Material(0.02)
WHITE_PLASTIC = Material(0.0)
ORANGE_PLASTIC = Material(0.2)
BLACK_PLASTIC = Material(0.62)
SPEAKER_CONE = Material(0.55)
RUBBER = Material(0.6)
DARK_METAL = Material(0.0)  # only its shaded sides are dark, which keeps small bodies readable
STEEL = Material(0.1)
CIRCUIT_BOARD = Material(0.3)
SCREEN = Material(0.62)
SOCKET = Material(0.5)

ALL = (
    BIRCH, WALNUT, PLEXIGLASS, IVORY_PLASTIC, WHITE_PLASTIC, ORANGE_PLASTIC, BLACK_PLASTIC,
    SPEAKER_CONE, RUBBER, DARK_METAL, STEEL, CIRCUIT_BOARD, SCREEN, SOCKET,
)
