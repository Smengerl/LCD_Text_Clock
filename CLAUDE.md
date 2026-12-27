# LCD Text Clock

## Exporting the print files

The files in `print/stl`, `print/png` and `print/zsb` are generated from the Fusion design `LCD` with the
[AutoExporter](https://github.com/Smengerl/fusion-exporter), expected next to this repository. Never edit them by hand.

With `LCD` open and active in Fusion, run from the root of this repository:

```bash
../fusion-exporter/fusion_export.py --doc LCD export --out print \
    --width 1024 --height 768 --transparent --visual shaded_hidden_edges
```

The options are required: without them the pictures are 800 x 600, opaque and in whatever style Fusion currently shows.

Expected result: 6 STL files, 6 part pictures, `print/zsb/full.png`, `without_print_face` empty:

`Upper_part`, `Lower_part`, `Upper_part_nobuttons`, `Lower_part_nobuttons`, `Pushbutton_base`, `Pushbutton_cover`

The same export in the dialog: **Export all parts to print**, chapter *Pictures*: width 1024, height 768,
visualization *Shaded, hidden edges*, *Transparent background* on.

The cutting template in `print/acrylic` is not part of the export. It shows the component `_Acrylic` (100 x 49 x 2 mm): if the plate
changes in Fusion, update PDF, DXF, SVG and PNG and the size in `README.md`.

### Settings kept in the Fusion design

Check them if the result differs (`fusion_export.py --doc LCD parts`):

- Each of the six parts has a print bed face (`mark`).
- `_Display`, `_ESP`, `_Acrylic` and `_Button PCB` are excluded from print (`exclude`). A leading `_` alone does not exclude a part.
- `Upper_part`, `Lower_part`, `_Display`, `_ESP`, `_Acrylic` and all screws are visible, all other parts hidden. `full.png` shows the visible ones.
- `Upper_part_nobuttons` and `Lower_part_nobuttons` are bodies without sketches. They do not follow changes of `Upper_part`
  and `Lower_part`: repeat each change there.

### After the export

- Look at the pictures, then check `git diff --stat`.
- If an STL changed, slice it again and update weight and print time in the BOM in `README.md`.
- The design is kept read-only (limit of 10 editable documents). If you unlock it for a change, save and lock it again.
