# LCD Text Clock

## Exporting the print files

The files in `print/stl`, `print/png`, `print/zsb` and `print/rendering` are generated from the Fusion design `LCD` with the
[AutoExporter](https://github.com/Smengerl/fusion-exporter), expected next to this repository. Never edit them by hand.

With `LCD` open and active in Fusion, run from the root of this repository:

```bash
../fusion-exporter/fusion_export.py --doc LCD export --out print \
    --width 1024 --height 768 --transparent --visual shaded_hidden_edges \
    --render-width 842 --render-height 632
```

The options are required: without them the pictures are 800 x 600, opaque and in whatever style Fusion currently shows.

Expected result: 6 STL files, 6 part pictures, `print/zsb/full.png`, 3 renderings (`front`, `back`, `iso`), `without_print_face` empty:

`Upper_part`, `Lower_part`, `Upper_part_nobuttons`, `Lower_part_nobuttons`, `Pushbutton_base`, `Pushbutton_cover`

The same export in the dialog: **Export all parts to print**, chapter *Pictures*: width 1024, height 768,
visualization *Shaded, hidden edges*, *Transparent background* on.

### Settings kept in the Fusion design

Check them if the result differs (`fusion_export.py --doc LCD parts`):

- Each of the six parts has a print bed face (`mark`).
- `_Display`, `_ESP` and `_Button PCB` are excluded from print (`exclude`). A leading `_` alone does not exclude a part.
- `Upper_part`, `Lower_part`, `_Display`, `_ESP` and all screws are visible, all other parts hidden. `full.png` shows the
  visible ones from the current view: set an isometric view (camera towards +x, -y, +z, z up) and zoom to fit.
- Named views, one rendering each (`fusion_export.py --doc LCD views`): `front` and `back` show the version with push
  buttons, `iso` the version without, lying on its back. Screws are hidden in the renderings.
- The printed parts have the material `PETG` (1.27 g/cm3) with their own appearance.

### After the export

- Look at the pictures, then check `git diff --stat`. A pale slanted veil over a picture is a Fusion display error:
  close the design without saving, open it again and repeat.
- Compare the screws and parts in `README.md` with `fusion_export.py --doc LCD bom`.
- If an STL changed, slice it again and update weight and print time in the BOM in `README.md`.
- The design is kept read-only (limit of 10 editable documents). If you unlock it for a change, save and lock it again.
