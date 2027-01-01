"""Every part of the synth, at its own place and with the offset that pulls it out.

Change an offset here to move a part in the exploded view.
"""

import numpy as np

from dimensions import (
    BOARD,
    CUTOFF,
    DECK_DEPTH,
    DEPTH,
    FRAME_TOP,
    FRONT_HEIGHT,
    HEIGHT,
    KNOBS,
    MIDDLE,
    PANEL,
    PANEL_BOLTS,
    PANEL_LENGTH,
    PANEL_THICKNESS,
    SIDES,
    SPEAKER_FRONT,
    SPEAKER_TOP,
)
from geometry import Assembly, Hole, X, Y, Z, screw_holes, vec
from materials import (
    BIRCH,
    BLACK_PLASTIC,
    CIRCUIT_BOARD,
    DARK_METAL,
    IVORY_PLASTIC,
    ORANGE_PLASTIC,
    PLEXIGLASS,
    RUBBER,
    SCREEN,
    SOCKET,
    SPEAKER_CONE,
    STEEL,
    WALNUT,
    WHITE_PLASTIC,
)

BACK_WALL_OFFSET = vec(0, 130, 360)
PANEL_OFFSET = vec(0, 1000, 60)
UNDER_PANEL_OFFSET = vec(0, 620, 60)
KNOB_LIFT = 120


def build():
    assembly = Assembly()
    add_floor(assembly)
    add_keyboard(assembly)
    for side in SIDES:
        add_speaker_chamber(assembly, side)
        add_speakers(assembly, side)
        add_cheek(assembly, side)
        add_deck(assembly, side)
    add_rear_strip(assembly)
    add_back_wall(assembly)
    add_electronics(assembly)
    add_midi_board(assembly)
    add_panel(assembly)
    add_parts_under_panel(assembly)
    add_lid_beam(assembly)
    return assembly


def add_floor(assembly):
    feet = assembly.add("feet", (0, -320, 0))
    for x in (40, 760):
        for z in (35, 385):
            feet.washer(RUBBER, vec(x, -12, z), Y, 16, 4, 12)

    base = assembly.add("base plate", (0, -250, 0))
    base.box(BIRCH, (12, 788), (0, BOARD), (0, DEPTH), ply=Y)

    frame = assembly.add("frame", (0, -165, 0))
    headphone_hole = Hole(vec(754, 33, 0), Z, 3)
    frame.box(BIRCH, (124, 676), (12, 32), (0, BOARD), ply=Z)
    frame.box(BIRCH, (350, 450), (12, FRAME_TOP), (165, 177), ply=Y)
    for x in ((12, 200), (600, 788)):
        frame.box(BIRCH, x, (12, FRAME_TOP), (DECK_DEPTH - BOARD, DECK_DEPTH), ply=Z)
    for x in (112, 676):
        frame.box(BIRCH, (x, x + BOARD), (12, FRAME_TOP), (12, 165), ply=X)
    frame.box(BIRCH, (12, 124), (12, FRAME_TOP), (0, BOARD), ply=Z)
    frame.box(BIRCH, (676, 788), (12, FRAME_TOP), (0, BOARD), ply=Z, holes=[headphone_hole])


def add_keyboard(assembly):
    left, front, width = 126.5, 13, 547
    white_keys = 22
    sharps_after = (0, 1, 3, 4, 5)  # white keys of an octave that have a black key to their right
    first_key, key_width = left + 48, 497 / white_keys

    keyboard = assembly.add("keyboard", (-50, -90, -330))
    keyboard.box(IVORY_PLASTIC, (left, left + width), (12, 35), (front, front + 148))
    keyboard.box(IVORY_PLASTIC, (left, left + width), (35, 53), (front + 96, front + 148))
    keyboard.box(IVORY_PLASTIC, (left, left + 46), (35, 50), (front, front + 96))
    for i in range(white_keys):
        key, following = first_key + i * key_width, first_key + (i + 1) * key_width
        keyboard.box(WHITE_PLASTIC, (key + 0.6, following - 0.6), (35, 48), (front + 1, front + 95))
        if i < white_keys - 1 and i % 7 in sharps_after:
            keyboard.box(BLACK_PLASTIC, (following - 6, following + 6), (45, 55), (front + 36, front + 95))
    for i in range(5):
        x = left + 165 + i * 27
        keyboard.cylinder(BLACK_PLASTIC, vec(x, 53, front + 124), Y, 7, 12)
        keyboard.cylinder(IVORY_PLASTIC, vec(x, 65, front + 124), Y, 4, 0.6)
    keyboard.box(SCREEN, (left + 105, left + 140), (53, 53.6), (front + 110, front + 138))
    for i in range(12):
        x = left + 310 + i * 17
        material = ORANGE_PLASTIC if i == 0 else SPEAKER_CONE
        keyboard.box(material, (x, x + 12), (53, 54.5), (front + 114, front + 126))
    for x in (left + 9, left + 26):
        keyboard.box(SPEAKER_CONE, (x, x + 12), (50, 50.6), (front + 14, front + 88))


def add_speaker_chamber(assembly, side):
    front_depth = BOARD / np.sin(SPEAKER_FRONT.angle)  # of the slanted board, measured along z
    lid_front = SPEAKER_TOP + front_depth
    lid_bottom = HEIGHT - BOARD
    lid_bottom_front = lid_front - BOARD / np.tan(SPEAKER_FRONT.angle)

    partition = assembly.add(f"{side.name} partition")
    partition.profile(
        BIRCH, (side.partition_left, side.partition_left + BOARD),
        [(DECK_DEPTH, 12), (DEPTH, 12), (DEPTH, HEIGHT), (SPEAKER_TOP, HEIGHT), (DECK_DEPTH, FRONT_HEIGHT)],
        ply=X, holes=[Hole(vec(side.partition_left, 42, 385), X, 4)],
    )

    chamber = assembly.add(f"{side.name} chamber", side.shift)
    chamber.box(BIRCH, side.chamber, (12, lid_bottom), (DEPTH - BOARD, DEPTH), ply=Z)
    chamber.box(BIRCH, side.chamber, (12, FRONT_HEIGHT), (DECK_DEPTH, DECK_DEPTH + BOARD), ply=Z)

    lid = assembly.add(f"{side.name} lid", side.shift + Y * 85)
    lid.profile(
        BIRCH, side.chamber,
        [(lid_bottom_front, lid_bottom), (DEPTH, lid_bottom), (DEPTH, HEIGHT), (lid_front, HEIGHT)],
        ply=Y,
    )

    _, up, normal = SPEAKER_FRONT.axes
    front = assembly.add(f"{side.name} front", side.shift + normal * 130)
    front.profile(
        BIRCH, side.chamber,
        [(DECK_DEPTH, FRONT_HEIGHT), (SPEAKER_TOP, HEIGHT), (lid_front, HEIGHT), (DECK_DEPTH + front_depth, FRONT_HEIGHT)],
        ply=normal,
        holes=[
            Hole(side.woofer, normal, 60), Hole(side.tweeter, normal, 22.5),
            *screw_holes(side.woofer, X, up, normal, 69, 2.2), *screw_holes(side.tweeter, X, up, normal, 28, 2),
        ],
    )


def add_speakers(assembly, side):
    _, up, normal = SPEAKER_FRONT.axes
    woofer, tweeter = side.woofer, side.tweeter

    drivers = assembly.add(f"{side.name} drivers", side.shift + normal * 265)
    drivers.washer(BLACK_PLASTIC, woofer, normal, 70, 58, 3.5)
    drivers.cylinder(RUBBER, woofer - normal * 8, normal, 58, 10)
    drivers.cylinder(SPEAKER_CONE, woofer + normal, normal, 49, 3)
    drivers.cylinder(BLACK_PLASTIC, woofer + normal * 2, normal, 19, 6)
    drivers.cylinder(DARK_METAL, woofer - normal * 42, normal, 36, 40)
    drivers.cylinder(BLACK_PLASTIC, woofer - normal * 68, normal, 42, 26)
    drivers.cylinder(BLACK_PLASTIC, tweeter, normal, 33, 3.2)
    drivers.cylinder(RUBBER, tweeter, normal, 21, 4.4)
    drivers.cylinder(IVORY_PLASTIC, tweeter, normal, 12.5, 6.5)
    drivers.cylinder(DARK_METAL, tweeter - normal * 34, normal, 22, 34)

    grilles = assembly.add(f"{side.name} grilles", side.shift + normal * 375)
    grilles.grille(woofer, X, up, 76.5, 59)
    grilles.grille(tweeter, X, up, 47.5, 35.75)

    screws = assembly.add(f"{side.name} speaker screws", side.shift + normal * 425)
    screws.screws(woofer, X, up, normal, 69)
    screws.screws(tweeter, X, up, normal, 41.5)


def add_cheek(assembly, side):
    outward, center = side.outward_axis, side.radiator
    width = (side.cheek_left, side.cheek_left + BOARD)

    cheek = assembly.add(f"{side.name} cheek", outward * side.cheek_distance)
    cheek.profile(WALNUT, width, [(0, 0), (DECK_DEPTH, 0), (DECK_DEPTH, FRONT_HEIGHT), (0, FRONT_HEIGHT)])
    cheek.profile(
        WALNUT, width,
        [(DECK_DEPTH, 0), (DEPTH, 0), (DEPTH, HEIGHT), (SPEAKER_TOP, HEIGHT), (DECK_DEPTH, FRONT_HEIGHT)],
        holes=[Hole(center, X, 55.75), *screw_holes(center, Z, Y, X, 63, 2.3)],
    )

    radiator = assembly.add(f"{side.name} radiator", outward * (side.cheek_distance + 150))
    radiator.washer(BLACK_PLASTIC, center, outward, 67.5, 55, 4)
    radiator.cylinder(RUBBER, center - outward * 6, outward, 55, 8)
    radiator.cylinder(SPEAKER_CONE, center, outward, 46, 3)
    radiator.cylinder(DARK_METAL, center + outward, outward, 24, 4)
    radiator.cylinder(DARK_METAL, center - outward * 30, outward, 40, 26)

    grille = assembly.add(f"{side.name} radiator grille", outward * (side.cheek_distance + 240))
    grille.grille(center, Z, Y, 76.5, 59)

    screws = assembly.add(f"{side.name} radiator screws", outward * (side.cheek_distance + 290))
    screws.screws(center, Z, Y, outward, 63)


def add_deck(assembly, side):
    offset = vec(*side.deck_offset)
    x = side.control_x

    deck = assembly.add(f"{side.name} deck", offset)
    holes = [Hole(vec(x, FRAME_TOP, control.z), Y, control.hole_radius) for control in side.controls]
    deck.box(BIRCH, side.deck, (FRAME_TOP, FRONT_HEIGHT), (0, DECK_DEPTH), ply=Y, holes=holes)

    magnets = assembly.add(f"{side.name} magnets", offset - Y * 38)
    for z in (6, 199):
        for y in (51, 42):  # one in the deck, one in the frame
            magnets.cylinder(STEEL, vec(x + 20, y, z), Y, 4, 3)

    controls = assembly.add(f"{side.name} controls", offset + Y * 55)
    for control in side.controls:
        add_control = add_deck_switch if control.is_switch else add_deck_knob
        add_control(controls, x, control.z)


def add_deck_knob(part, x, z):
    part.cylinder(IVORY_PLASTIC, vec(x, 60, z), Y, 14, 2)
    part.cylinder(BLACK_PLASTIC, vec(x, 60, z), Y, 11, 17)
    part.box(WHITE_PLASTIC, (x - 1, x + 1), (77, 77.6), (z, z + 10))
    part.cylinder(STEEL, vec(x, 40, z), Y, 3, 20)


def add_deck_switch(part, x, z):
    part.cylinder(IVORY_PLASTIC, vec(x, 60, z), Y, 12.5, 2)
    part.profile(BLACK_PLASTIC, (x - 8, x + 8), [(z - 9, 62), (z + 9, 62), (z + 9, 70), (z - 9, 64)])
    part.cylinder(DARK_METAL, vec(x, 42, z), Y, 9.5, 18)


def add_rear_strip(assembly):
    strip = assembly.add("rear strip", (0, -20, 0))
    finger_notch = Hole(vec(400, FRAME_TOP, 214), Y, 17)
    strip.box(BIRCH, (124, 676), (FRAME_TOP, FRONT_HEIGHT), (165, DECK_DEPTH), ply=Y, holes=[finger_notch])


def add_back_wall(assembly):
    wall = assembly.add("back wall", BACK_WALL_OFFSET)
    jack_holes = [Hole(vec(222, y, 400), Z, 7) for y in (238, 210)]
    wall.box(BIRCH, MIDDLE, (12, 281), (DEPTH - BOARD, DEPTH), ply=Z, holes=jack_holes)


def add_electronics(assembly):
    """Everything that is mounted on the back wall. Simplified: no cables, few components."""

    def add_in_front_of_wall(name, distance):
        return assembly.add(name, BACK_WALL_OFFSET - Z * distance)

    teensy = add_in_front_of_wall("teensy", 50)
    teensy.box(CIRCUIT_BOARD, (244, 280), (203, 239), (390, 392))  # Audio Shield
    teensy.box(CIRCUIT_BOARD, (246, 307), (212, 230), (379, 381))
    for i in range(14):
        x = 247 + i * 4.3
        for y in (213, 229):
            teensy.box(STEEL, (x, x + 2), (y - 1, y + 1), (377, 390))
    teensy.box(BLACK_PLASTIC, (262, 275), (215, 227), (376.5, 379))
    teensy.box(IVORY_PLASTIC, (300, 309), (217, 225), (376, 379))
    teensy.box(IVORY_PLASTIC, (240, 249), (224, 232), (385, 390))

    amplifier = add_in_front_of_wall("amplifier", 60)
    amplifier.box(CIRCUIT_BOARD, (330, 440), (190, 260), (399, 401))
    amplifier.box(BLACK_PLASTIC, (380, 425), (215, 255), (385, 399))
    for i in range(7):
        amplifier.box(BLACK_PLASTIC, (381 + i * 6.4, 383 + i * 6.4), (215, 255), (380, 385))
    for i in range(5):
        amplifier.cylinder(IVORY_PLASTIC, vec(345 + i * 14, 206, 399), -Z, 6, 18)
    for i in range(6):
        amplifier.box(IVORY_PLASTIC, (336 + i * 17, 350 + i * 17), (191, 199), (389, 399))
    for x in (334, 436):
        for y in (194, 256):
            amplifier.cylinder(STEEL, vec(x, y, 401), Z, 2.5, 7)

    small = add_in_front_of_wall("small electronics", 60)
    small.box(CIRCUIT_BOARD, (480, 512), (225, 240), (401, 404))  # USB-PD trigger
    small.box(BLACK_PLASTIC, (490, 505), (228, 238), (397, 401))
    small.box(ORANGE_PLASTIC, (535, 565), (232, 243), (396, 404))  # fuse
    small.cylinder(IVORY_PLASTIC, vec(450, 221, 401), X, 6.25, 20)  # capacitor
    small.box(CIRCUIT_BOARD, (245, 295), (150, 200), (401, 403))  # amplifier programmer
    small.box(BLACK_PLASTIC, (258, 280), (166, 184), (397, 401))

    jacks = add_in_front_of_wall("jacks", 45)
    for y in (238, 210):
        jacks.cylinder(STEEL, vec(222, y, 395), Z, 7, 22)
        jacks.cylinder(BLACK_PLASTIC, vec(222, y, 417), Z, 10, 4)

    banks = add_in_front_of_wall("power banks", 60)
    add_power_bank(banks, DARK_METAL, (300, 375), top=162, front=383, sockets=(330, 350))
    add_power_bank(banks, IVORY_PLASTIC, (385, 455), top=157, front=390, sockets=(412,))


def add_power_bank(part, material, x, top, front, sockets):
    back = DEPTH - BOARD
    middle = (front + back) / 2
    part.box(material, x, (12, top), (front, back))
    part.box(BLACK_PLASTIC, (x[0] - 2, x[1] + 2), (114, 126), (front - 2, front))  # hook-and-loop strap
    for socket in sockets:
        part.box(SOCKET, (socket, socket + 10), (top, top + 1), (middle - 3, middle + 3))


def add_midi_board(assembly):
    board = assembly.add("midi board", (70, -165, -125))
    board.box(CIRCUIT_BOARD, (214, 265), (17, 19), (380, 403))
    for x in (218, 239.5):
        board.box(BLACK_PLASTIC, (x, x + 20.5), (19, 38), (380, 401))
        board.cylinder(IVORY_PLASTIC, vec(x + 10.2, 28.5, 381), -Z, 7.5, 1.6)


def add_slab(part, material, across, along, lift, holes=()):
    """Block that lies parallel to the control panel."""
    outline = [(across[0], along[0]), (across[1], along[0]), (across[1], along[1]), (across[0], along[1])]
    part.prism(material, outline, PANEL.axes, *lift, origin=PANEL.origin, holes=holes)


def add_panel(assembly):
    normal = PANEL.normal
    panel = assembly.add("panel", PANEL_OFFSET)
    add_slab(
        panel, PLEXIGLASS, (1, 399), (0, PANEL_LENGTH), (-PANEL_THICKNESS, 0),
        holes=[
            *(Hole(PANEL.point(knob.across, knob.along), normal, 4) for knob in KNOBS),
            *(Hole(PANEL.point(*bolt), normal, 1.7) for bolt in PANEL_BOLTS),
        ],
    )

    bolts = assembly.add("panel bolts", PANEL_OFFSET + normal * KNOB_LIFT)
    for bolt in PANEL_BOLTS:
        bolts.cylinder(STEEL, PANEL.point(*bolt), normal, 3, 2)
        bolts.cylinder(STEEL, PANEL.point(*bolt, -12), normal, 1.5, 12)

    knobs = assembly.add("knobs", PANEL_OFFSET + normal * KNOB_LIFT)
    random = np.random.default_rng(4)  # fixed seed: the same knob positions in every drawing
    for knob in KNOBS:
        add_panel_knob(knobs, knob, angle=random.uniform(-2.3, 2.3))


def add_panel_knob(part, knob, angle):
    normal, center, radius = PANEL.normal, PANEL.point(knob.across, knob.along), knob.radius
    height = {CUTOFF.radius: 21, 12: 17}.get(radius, 13)
    skirt = 3 if knob is CUTOFF else 1.5
    pointer = np.sin(angle) * X + np.cos(angle) * PANEL.up
    part.cylinder(IVORY_PLASTIC, center, normal, radius + skirt, 1.5)
    part.cylinder(BLACK_PLASTIC, center, normal, radius, height)
    part.cylinder(DARK_METAL, center, normal, radius * 0.65, height + 0.7)
    part.cylinder(WHITE_PLASTIC, center + pointer * radius * 0.15 + normal * height, pointer, 1, radius * 0.7)


def add_parts_under_panel(assembly):
    pots = assembly.add("pots and encoders", UNDER_PANEL_OFFSET)
    for knob in KNOBS:
        add_encoder_or_pot = add_encoder if knob.is_on_encoder_board else add_pot
        add_encoder_or_pot(pots, knob)
    add_slab(pots, CIRCUIT_BOARD, (162, 238), (183, 205), (-14, -12))  # board with four encoders
    for across in (38, 362):  # boards with one encoder
        add_slab(pots, CIRCUIT_BOARD, (across - 13, across + 13), (225, 251), (-16, -14))

    display = assembly.add("display", UNDER_PANEL_OFFSET)
    add_slab(display, CIRCUIT_BOARD, (163, 237), (216, 260), (-9, -7))
    add_slab(display, BLACK_PLASTIC, (168, 232), (221, 255), (-7, -3))
    add_slab(display, SCREEN, (171, 229), (224, 252), (-3, -2.6))
    for end, along in ((226, 245), (206, 238), (218, 231)):
        add_slab(display, WHITE_PLASTIC, (176, end), (along, along + 3), (-2.6, -2.3))

    boards = assembly.add("expander boards", UNDER_PANEL_OFFSET)
    for across in (38, 98, 302, 362):  # port expanders
        add_slab(boards, CIRCUIT_BOARD, (across - 13, across + 13), (254, 270), (-11, -9))
        add_slab(boards, BLACK_PLASTIC, (across - 7, across + 7), (259, 265), (-9, -7))
    for across in (68, 332):  # multiplexers
        add_slab(boards, CIRCUIT_BOARD, (across - 12, across + 12), (165, 205), (-20, -18))
        add_slab(boards, BLACK_PLASTIC, (across - 5, across + 5), (172, 196), (-18, -16))

    stiffener = assembly.add("stiffener", UNDER_PANEL_OFFSET - Y * 55)
    add_slab(stiffener, PLEXIGLASS, (12, 388), (117, 127), (-30, -PANEL_THICKNESS))


def add_encoder(part, knob):
    part.cylinder(STEEL, PANEL.point(knob.across, knob.along, -5), PANEL.normal, 3, 14)
    add_slab(part, STEEL, (knob.across - 6, knob.across + 6), (knob.along - 6, knob.along + 6), (-12, -5))


def add_pot(part, knob):
    center, normal = PANEL.point(knob.across, knob.along, -5), PANEL.normal
    part.cylinder(STEEL, center, normal, 3, 18)
    part.cylinder(STEEL, center, normal, 4, 7)
    part.cylinder(DARK_METAL, center - normal * 9, normal, 8.5, 9)
    add_slab(part, IVORY_PLASTIC, (knob.across - 7, knob.across + 7), (knob.along - 14, knob.along - 6), (-14, -12))


def add_lid_beam(assembly):
    front_top, slope = 392.11, np.tan(PANEL.angle)
    notch_front = front_top - 18 / slope
    beam = assembly.add("lid beam", (0, 605, 75))
    beam.profile(BIRCH, MIDDLE, [(front_top, 300), (DEPTH, 300), (DEPTH, 282), (notch_front, 282)])
    beam.profile(BIRCH, MIDDLE, [(front_top - 30 / slope, 270), (407.5, 270), (407.5, 282), (notch_front, 282)])

    hinge = assembly.add("hinge", (0, 575, 145))
    hinge.cylinder(STEEL, vec(202, 281.5, 422), X, 2.5, 395)
    hinge.box(STEEL, (202, 597), (266, 281), (DEPTH, DEPTH + 1))
    hinge.box(STEEL, (202, 597), (282, 297), (DEPTH, DEPTH + 1))
