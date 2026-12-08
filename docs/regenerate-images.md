# Regenerating the images

The board renders and layer plots in `docs/` are generated from the board files with
`kicad-cli`, so they can be rebuilt after a layout change instead of re-screenshotted.
The architecture diagram is drawn by hand, and `robot-iso.png` comes from the
mechanical model (see the end of this page).

On Windows the binary is at:

    "C:/Program Files/KiCad/10.0/bin/kicad-cli.exe"

Run from the repository root. `$N` is the image prefix and `$B` the board file:

| `$N` | `$B` |
|---|---|
| `carrier` | `hardware/two_axis_balancing_carrier_mcu_version/two_axis_balancing_carrier_mcu_version/two_axis_balancing_carrier_mcu_version.kicad_pcb` |
| `power` | `hardware/two_axis_balancing_power/two_axis_balancing_power.kicad_pcb` |

The carrier images are of rev 2 (bare STM32G474). The rev 1 board under
`hardware/two_axis_balancing_carrier/` is no longer rendered.

## 3D renders

    kicad-cli pcb render -o docs/$N-iso.png --quality high --perspective \
      --rotate '-30,0,-35' --zoom 0.7 --width 1800 --height 1350 \
      --background transparent $B

    kicad-cli pcb render -o docs/$N-top.png --side top --quality high \
      --width 1800 --height 1350 --background transparent $B

Transparent backgrounds are deliberate. They read correctly on both GitHub's light
and dark themes.

Both boards have a black solder mask set in their stackup (Board Setup > Physical
Stackup), and that is what the 3D viewer and the exported STEP models show. The renders
here are green instead, so they are made from a temporary copy of each project with the
mask colour changed, leaving the real board files alone:

    cp -r hardware/<project folder> /tmp/render-copy
    sed -i 's/(color "#101012F5")/(color "Green")/' /tmp/render-copy/*.kicad_pcb

Then run the two commands above with `$B` pointing at the board in the copy.

## Copper layers

One SVG per layer, with the board outline for reference:

    for lp in "F.Cu:f-cu" "In1.Cu:in1-cu" "In2.Cu:in2-cu" "B.Cu:b-cu"; do
      L="${lp%%:*}"; S="${lp##*:}"
      kicad-cli pcb export svg -o "docs/$N-layer-$S.svg" --mode-single \
        --layers "$L,Edge.Cuts" --exclude-drawing-sheet --page-size-mode 2 \
        --check-zones $B
    done

Then darken the board outline, since KiCad plots `Edge.Cuts` as `#D0D2CD` which
disappears on a white page:

    sed -i 's/#D0D2CD/#555555/g' docs/*-layer-*.svg

Silkscreen is left out on purpose. KiCad plots it as `#F2EDA1`, which is effectively
invisible against GitHub's light background. `B.Cu` is not mirrored, so every layer
lines up with every other one.

## Robot render

`docs/robot-iso.png` is a view of the assembly in `mechanical/out/robot_v2.step`,
exported from the CAD model.

## Notes

- `--check-zones` refills pours before plotting, so the layer images always match the
  current zone settings.
- Close the KiCad PCB editor first. `kicad-cli` reads from disk, and an open editor
  can overwrite the board file when it saves.
- Regenerating always shows every file as modified. Raytraced PNGs differ by a few
  hundred bytes between runs and the SVGs carry a timestamp, so use a diff of the
  drawing elements rather than `git status` to tell whether anything really changed.
