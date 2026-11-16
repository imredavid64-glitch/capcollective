# Cap Collective — CAD Folder

This folder holds all fabrication files (laser, CNC, 3D print).

## Contents
| File | Type | Machine | Purpose |
|------|------|---------|---------|
| `collection_box.scad` | OpenSCAD source | Laser (DXF) | Flat panels for the collection box |
| `coaster_press_frame.scad` | OpenSCAD source | Laser (DXF) | Heat-press frame to mold 4 coasters |
| `keychain_mold.scad` | OpenSCAD source | 3D printer (STL) | Two-part keychain mold, **form-and-fit prototype only** (see warning below) |
| `collection_box.dxf` | Export | Laser cutter | Ready to cut (regenerate after editing dimensions) |
| `coaster_press_frame.dxf` | Export | Laser cutter | Ready to cut (regenerate after editing dimensions) |
| `keychain_mold.stl` | Export | 3D printer | Ready to slice for a shape/fit check only (regenerate after editing dimensions) |
| `[your files]` | .f3d / .step | — | Final production files (to be added) |

Exports were generated with OpenSCAD 2021.01 from the current parameters. If you
change any parameter, re-export so the DXF/STL matches the source.

## How to export
**OpenSCAD (.scad):**
1. Install OpenSCAD (free — openscad.org).
2. Open the file and edit the parameters at the top.
3. **2D laser file:** View → Top (numpad 7) → File → Export → Export as DXF.
4. **3D print file:** Render (F6) → File → Export → Export as STL.

## Naming convention
```
part_variant_version.ext
box_front_v1.dxf
mold_keychain_v1.stl
coaster_jig_v1.dxf
```

## Safety and material warnings (read before using any of these files)

- **Keychain mold:** a 3D-printed mold (PETG, ASA, PLA) cannot take molten HDPE or PP. It will soften and deform at injection temperatures. Use the printed version only to check shape and fit. For real injection, have the same geometry machined in aluminum and get your safety lead's approval first. To close the mold, flip the socket half over the X axis (the long axis) and set it on the pin half.
- **Coaster press frame:** it sits in a heat press at about 140 C. Do not cut it from acrylic or plywood. Use a metal plate (for example aluminum) cut by waterjet, CNC or a fabricator.
- **Collection box:** bottom and lid are the full footprint, the sides run the full depth, and the front and back fit between the sides (the header of `collection_box.scad` has the check sums).
- These are starter designs. Print or cut a trial piece and check every dimension before you cut your final material.

## Notes
- The `.scad` files are **parametric starters** — adjust all dimensions to your material and needs.
- Set `SHOW_LABELS = false` before exporting a DXF for cutting (labels are reference only).
- All dimensions are in **millimeters**.
- When adding your own CAD files, update `../14_ASSET_CAD_AND_TOOLS_INDEX.md` Section 2.1.
