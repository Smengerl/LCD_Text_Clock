# LCD Text Clock

## Where the files come from

| Files | Source |
| ----- | ------ |
| `print/stl`, `print/png`, `print/zsb`, `print/rendering` | Fusion design `LCD`, [AutoExporter](#exporting-the-print-files) |
| `print/gallery` (pictures in the README) | Fusion design `LCD`, [`print/render_gallery.py`](#gallery-renderings) |
| `print/assembly.gif` | Fusion design `LCD`, storyboard `Drehbuch1`, [video](#assembly-animation) |
| `print/fusion_export.f3z` | Fusion design `LCD`, [archive](#fusion-archive) |
| `print/acrylic` | made by hand from the size of the component `_Acrylic`, see below |
| `print/photos` | photos |
| `schematics/schematic.svg` | `python3 schematics/schematic.py`, change the wiring in the script, never the SVG |

After a change of the design, renew all files that come from it.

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

The cutting template in `print/acrylic` is not part of the export. It shows the component `_Acrylic` (100 x 49 x 2 mm): if the plate
changes in Fusion, update PDF, DXF, SVG and PNG and the size in `README.md`.

### Settings kept in the Fusion design

Check them if the result differs (`fusion_export.py --doc LCD parts`):

- Each of the six parts has a print bed face (`mark`).
- `_Display`, `_ESP`, `_Acrylic` and `_Button PCB` are excluded from print (`exclude`). A leading `_` alone does not exclude a part.
- `Upper_part`, `Lower_part`, `_Display`, `_ESP`, `_Acrylic` and all screws are visible, all other parts hidden. `full.png` shows
  the visible ones from the current view: set an isometric view (camera towards +x, -y, +z, z up) and zoom to fit.
  The export changes the view: close the design without saving afterwards.
- Named views, one rendering each (`fusion_export.py --doc LCD views`): `front` and `back` show the version with push
  buttons, `iso` the version without. Screws are hidden in the renderings.
- The printed parts have the material `PETG` (1.27 g/cm3) with their own appearance.
- `Upper_part_nobuttons` and `Lower_part_nobuttons` are bodies without sketches. They do not follow changes of `Upper_part`
  and `Lower_part`: repeat each change there.

### After the export

- Look at the pictures, then check `git diff --stat`. An STL can differ only in the order of its triangles: that is not a change.
  A pale slanted veil over a picture is a Fusion display error: close the design without saving, open it again and repeat.
- Compare the screws in `README.md` with `fusion_export.py --doc LCD bom` (4 each of M3x5, M3x8, M3x10).
- If an STL changed, slice it again and update weight and print time in the BOM in `README.md`.
- The design is kept read-only (limit of 10 editable documents). If you unlock it for a change, save and lock it again.

## Assembly animation

`print/assembly.gif` is the storyboard `Drehbuch1` of the design (workspace *Animation*, 13 s), published as a video and
converted to GIF.

1. Open `LCD`. The video takes the visibility of the design, which hides the push button parts for the export: show
   `Pushbutton_base`, `Pushbutton_cover` and `_Button PCB`, do not save this. Then switch to the workspace *Animation*.
2. Switch view recording **on** (*View*). When it is off, the video ignores the camera moves of the storyboard. While it
   is on, do not zoom, pan or orbit: each move is recorded as a new camera action.
3. *Publish > Publish Video*: all storyboards, 800 x 600. Save as MP4 on the computer, outside this repository.
4. Convert it from the root of this repository, with the path of the video instead of `LCD.mp4`:

   ```bash
   ffmpeg -y -i LCD.mp4 -vf "fps=12.5,split[a][b];[a]palettegen=stats_mode=full[p];[b][p]paletteuse=dither=none:diff_mode=rectangle" -loop 0 print/assembly.gif
   ```

5. Check the GIF: 800 x 600, 13 s, about 3.6 MB. It starts with a close-up of the push button base and the buttons, then shows the inside of
   the lower part, then the acrylic plate and the display.
6. Close the design without saving and open it again. Otherwise Fusion can stay in the animation and the AutoExporter
   stops with `Switch to the workspace "Design" and export again`.

## Fusion archive

`print/fusion_export.f3z` is the complete design including the linked screws and the storyboard. Save the design first, wait
until the upload is finished, then *File > Export*, type *f3z*, on the computer. If the file is empty, export again.

## Gallery renderings

`print/render_gallery.py` renders the README pictures with Fusion's local renderer. Run it after a change that shows: open
`LCD` read-only and without unsaved changes, run the script in Fusion (MCP or *Scripts and Add-Ins*), then close the design
**without saving**. Camera angles and exploded offsets are at the top of the script. It takes several minutes per picture if
Fusion is in the background. `print/rendering` still comes from the AutoExporter and is not shown in the README.
