# Recipe: redraw the exploded view

```yaml
id: redraw-the-exploded-view
status: implemented
version: 1
related:
  - ../../hardware/README
```

Use this when the cabinet or its parts change, or when you want to move a part in the
drawing. The script in [`tools/exploded-view`](../../tools/exploded-view/draw.py) builds a 3D
model and draws it with a pencil look.

## Steps

1. Install Python 3.12 or newer, a C compiler with OpenMP, and the libraries:

   ```bash
   pip install -r tools/exploded-view/requirements.txt
   ```

2. Make the change in the file that owns it:

   | What changes | File |
   |---|---|
   | A size, or the layout of the panel | `dimensions.py` |
   | A part, or how far it is pulled out | `cabinet.py` |
   | A label, the title or the lines of assembly | `annotations.py` |
   | How dark a material looks | `materials.py` |
   | The pencil and paper | `pencil.py` |
   | The view, or the size of the image | `draw.py` |

3. Draw it. This replaces `docs/images/exploded-view.jpg`:

   ```bash
   python tools/exploded-view/draw.py
   ```

4. Look at the result, full size. Check that no label covers a part.

## Gotchas

- Labels have a fixed place on the sheet, but their lines follow the parts. After moving a
  part, a label may need to move as well.
- The compiler of Apple has no OpenMP. Install GCC, and choose it with `CC=gcc-14` or similar.
- Shapes must be convex. Build other shapes from several pieces, as the cheeks do.
- The model is simplified: no cables, and few components on the boards.
- The drawing uses a fixed random seed, so the same model gives the same drawing.
