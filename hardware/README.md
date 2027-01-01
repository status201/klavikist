# Cabinet

*Audience: woodworkers and CNC workshops.*

The cabinet is 800 × 420 × 300 mm (width × depth × height). The documents are in Dutch, and
all sizes are in millimetres. Part numbers are the same in every file.

| File | Contents |
|---|---|
| [overview-nl.jpg](overview-nl.jpg) | Work drawing of the whole cabinet on one sheet |
| [cabinet-drawings-nl.pdf](cabinet-drawings-nl.pdf) | Views, cutting list, joints, layout and wiring of the final synth |
| [assembly-manual-nl.pdf](assembly-manual-nl.pdf) | Assembly in 86 illustrated steps |
| [cnc/](cnc/) | Files for the machine |

The [exploded view](../docs/images/exploded-view.jpg) is drawn by a script. After a change to
the cabinet, [redraw it](../specs/recipes/redraw-the-exploded-view.md).

Only the latest version is kept here. Older ones are in the Git history.

## CNC files

| File | Material | Contents |
|---|---|---|
| `panels-12mm.dxf` | Birch plywood, 12 mm | Flat parts |
| `panels-6mm.dxf` | Birch plywood, 6 mm | Front decks and rear strip |
| `cheeks-12mm.dxf` | Walnut, 12 mm | The two side panels |
| `mitred-parts.step` | Birch plywood, 12 mm | Parts with slanted edges |
| `lid-beam.step` | Beech, pine or spruce | Beam that carries the lid |
| `all-parts.step` | | All parts together, as a reference |

The DXF files use millimetres and have one layer per operation:

| Layer | Operation |
|---|---|
| `CUT_OUTSIDE` | Cut on the outside of the line |
| `CUT_INSIDE` | Cut on the inside of the line |
| `DRILL` | Drill through |
| `POCKET_3`, `POCKET_7` | Pocket of 3 or 7 mm deep |
| `IGNORE` | Sheet outline and notes, do not cut |

**Measure the sheets first.** The drawings assume exactly 12.0 and 6.0 mm. Real plywood is
often a few tenths thinner, which changes the joints. Adapt the files before cutting.
