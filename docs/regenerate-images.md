# Regenerating the images

The board renders and layer plots in `docs/` are made with `kicad-cli` from the board
files, so after a layout change I can rebuild them instead of taking new screenshots.
The architecture diagram is drawn by hand, and `robot-iso.png` comes from the mechanical
model (see the end of this page).

On Windows `kicad-cli` is here:

    "C:/Program Files/KiCad/10.0/bin/kicad-cli.exe"

Run everything from the repo root. `$N` is the image name prefix and `$B` is the board file:

| `$N` | `$B` |
|---|---|
| `carrier` | `hardware/two_axis_balancing_carrier_mcu_version/two_axis_balancing_carrier_mcu_version/two_axis_balancing_carrier_mcu_version.kicad_pcb` |
| `power` | `hardware/two_axis_balancing_power/two_axis_balancing_power.kicad_pcb` |

The carrier images show rev 2 (bare STM32G474). I no longer render the rev 1 board in
`hardware/two_axis_balancing_carrier/`.

## 3D renders

    kicad-cli pcb render -o docs/$N-iso.png --quality high --perspective \
      --rotate '-30,0,-35' --zoom 0.7 --width 1800 --height 1350 \
      --background transparent $B

    kicad-cli pcb render -o docs/$N-top.png --side top --quality high \
      --width 1800 --height 1350 --background transparent $B

The backgrounds are transparent so the images look right in both GitHub's light and dark
themes.

Both boards have black solder mask set in the stackup (Board Setup > Physical Stackup),
which is what the 3D viewer and the STEP exports show. I wanted the renders here in
green, so I make them from a temporary copy of each project with the mask color changed.
That way the real board files aren't touched:

    cp -r hardware/<project folder> /tmp/render-copy
    sed -i 's/(color "#101012F5")/(color "Green")/' /tmp/render-copy/*.kicad_pcb

Then run the two commands above with `$B` pointing at the board in the copy.

## Copper layers

One SVG per layer, with the board outline included for reference:

    for lp in "F.Cu:f-cu" "In1.Cu:in1-cu" "In2.Cu:in2-cu" "B.Cu:b-cu"; do
      L="${lp%%:*}"; S="${lp##*:}"
      kicad-cli pcb export svg -o "docs/$N-layer-$S.svg" --mode-single \
        --layers "$L,Edge.Cuts" --exclude-drawing-sheet --page-size-mode 2 \
        --check-zones $B
    done

Then darken the board outline. KiCad plots `Edge.Cuts` as `#D0D2CD`, which disappears on
a white page:

    sed -i 's/#D0D2CD/#555555/g' docs/*-layer-*.svg

I left the silkscreen out because KiCad plots it as `#F2EDA1`, which is basically
invisible on GitHub's light background. `B.Cu` is not mirrored, so all the layers line
up with each other.

## Robot render

`docs/robot-iso.png` is a view of the assembly in `mechanical/out/robot_v2.step`,
exported from the CAD model.

## Notes

- `--check-zones` refills the pours before plotting, so the layer images always match
  the current zone settings.
- Close the KiCad PCB editor first. `kicad-cli` reads the file from disk, and an open
  editor can overwrite the board file when it saves.
- Every file shows up as modified after regenerating, even if nothing changed. The
  raytraced PNGs differ by a few hundred bytes between runs and the SVGs have a
  timestamp in them, so `git status` can't tell whether anything really changed. Diff
  the drawing elements instead.
