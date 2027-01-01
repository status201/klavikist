"""What is written and drawn around the parts: title, labels and lines of assembly."""

from dimensions import (
    BOARD,
    CUTOFF,
    DECK_DEPTH,
    DEPTH,
    FRAME_TOP,
    FRONT_HEIGHT,
    HEIGHT,
    KNOBS,
    LEFT,
    MIDDLE,
    PANEL,
    PANEL_LENGTH,
    PANEL_THICKNESS,
    RIGHT,
    SIDES,
    SPEAKER_FRONT,
    SPEAKER_TOP,
)
from geometry import X, Z, vec
from sheet import NORMAL


def add_frame(sheet):
    for margin in (40, 62):
        sheet.frame(margin)


def add_title(sheet):
    sheet.write((150, 120), "KLAVIKIST", 200)
    sheet.write((165, 375), "exploded view", 84)
    sheet.write((168, 490), "cabinet v15 · 800 × 420 × 300 mm", 46, NORMAL)


def add_labels(sheet, assembly):
    def label(part, point, *args, **options):
        sheet.label(assembly[part].at(point), *args, **options)

    label("panel bolts", PANEL.point(374.5, 291.5, 2), (2500, 170), "M3 bolts")
    label("knobs", PANEL.point(CUTOFF.across, CUTOFF.along, 21), (640, 760), "Knobs",
          ["the big one is the cutoff"], leader="right")
    label("panel", PANEL.point(385, 190), (2660, 480), "Control panel", ["plexiglass, 5 mm"])
    label("display", PANEL.point(226, 250), (2760, 800), "OLED display", ["with an encoder below", "each column"])
    label("lid beam", vec(560, 290, 405), (2900, 1130), "Lid beam", ["with piano hinge"])
    label("pots and encoders", PANEL.point(38, 62, -14), (640, 1200), "Pots and encoders",
          ["mounted under the panel"], leader="right")
    label("left lid", vec(60, 300, 380), (880, 1455), "Speaker chamber", ["birch plywood, 12 mm"], leader="right")
    label("teensy", vec(250, 225, 390), (1810, 1790), "Teensy 4.1", ["with Audio Shield"], leader="right")
    label("amplifier", vec(436, 255, 399), (2960, 1600), "Amplifier", ["four channels, with DSP"])
    label("power banks", vec(303, 60, 383), (1850, 2030), "Power banks", ["for the logic and", "the amplifier"], leader="right")
    label("right cheek", vec(800, 230, 350), (3010, 2400), "Cheek", ["walnut, 12 mm"])
    label("right radiator", vec(806, 155, 345), (3040, 2770), "Passive radiator")
    label("right radiator grille", vec(800, 28, 320), (2800, 3420), "Grille", leader="right")
    label("right drivers", RIGHT.tweeter + SPEAKER_FRONT.normal * 4, (1850, 2300), "Tweeter", leader="right")
    label("left drivers", LEFT.woofer - vec(0, 60, 25), (1010, 2620), "Woofer")
    label("left deck", vec(30, 58, 20), (190, 2860), "Loose deck", ["held by magnets"], leader="right")
    label("keyboard", vec(180, 22, 13), (330, 3330), "KeyStep 37", leader="right")
    label("base plate", vec(430, 6, 0), (900, 3600), "Base plate", ["birch plywood, 12 mm"], leader="right")
    label("right controls", vec(732, 66, 145), (2640, 3640), "Controls", ["volume and power switches"])


def add_axes(sheet, assembly):
    """Shows where parts belong."""

    def connect(first, first_point, second, second_point=None, **options):
        second_point = first_point if second_point is None else second_point
        sheet.axis(assembly[first].at(first_point), assembly[second].at(second_point), **options)

    for side in SIDES:
        add_speaker_axes(connect, side)
        add_chamber_axes(connect, side)
        add_cheek_axes(connect, side)
        add_deck_axes(connect, side)
        for x in side.chamber:
            corner = vec(x, BOARD, DEPTH)
            sheet.axis(assembly[f"{side.name} chamber"].at(corner), assembly["base plate"].at(corner) + side.shift)

    for x in (40, 760):
        for z in (35, 385):
            connect("feet", vec(x, 0, z), "base plate")
    for x, z in ((12, 0), (788, 0), (124, 0), (676, 0), (12, 205), (788, 205), (350, 165), (450, 165)):
        connect("frame", vec(x, BOARD, z), "base plate")

    add_path_to_base(sheet, assembly, "keyboard", [vec(x, BOARD, 161) for x in (126.5, 673.5)])
    add_path_to_base(sheet, assembly, "back wall", [vec(x, BOARD, DEPTH) for x in MIDDLE])
    for name, x, y in (("teensy", 262, 221), ("amplifier", 385, 221), ("power banks", 337, 90), ("power banks", 420, 90)):
        connect(name, vec(x, y, 400), "back wall", vec(x, y, DEPTH - BOARD))

    for knob in KNOBS:
        connect("knobs", PANEL.point(knob.across, knob.along), "panel", strength=130)
    for across in (1, 399):
        connect("panel", PANEL.point(across, PANEL_LENGTH, -PANEL_THICKNESS), "pots and encoders")


def add_path_to_base(sheet, assembly, name, points):
    """Goes straight down first, and then over the floor to the place of the part."""
    offset, base = assembly[name].offset, assembly["base plate"]
    for point in points:
        above_floor = base.at(point) + X * offset[0] + Z * offset[2]
        sheet.axis(assembly[name].at(point), above_floor, base.at(point))


def add_speaker_axes(connect, side):
    normal = SPEAKER_FRONT.normal
    for center in (side.woofer, side.tweeter):
        connect(f"{side.name} speaker screws", center + normal * 25, f"{side.name} chamber", center - normal * 60)


def add_chamber_axes(connect, side):
    chamber = f"{side.name} chamber"
    for x in side.chamber:
        connect(f"{side.name} front", vec(x, FRONT_HEIGHT, DECK_DEPTH), chamber)
        connect(f"{side.name} front", vec(x, HEIGHT, SPEAKER_TOP), chamber)
        connect(f"{side.name} lid", vec(x, HEIGHT - BOARD, DEPTH), chamber)


def add_cheek_axes(connect, side):
    chamber, outward = f"{side.name} chamber", side.outward_axis
    connect(f"{side.name} radiator screws", side.radiator + outward * 30, chamber, side.radiator - outward * 40)
    inner_face = side.outer_face - side.outward * BOARD
    for y, z in ((HEIGHT, SPEAKER_TOP), (HEIGHT, DEPTH), (0, DEPTH), (FRONT_HEIGHT, DECK_DEPTH)):
        connect(f"{side.name} cheek", vec(inner_face, y, z), chamber)


def add_deck_axes(connect, side):
    deck, x = f"{side.name} deck", side.control_x
    for control in side.controls:
        connect(f"{side.name} controls", vec(x, 50, control.z), deck, vec(x, FRAME_TOP, control.z))
    for z in (6, 199):
        connect(deck, vec(x + 20, FRAME_TOP, z), f"{side.name} magnets", vec(x + 20, 30, z))
