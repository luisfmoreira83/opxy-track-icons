# Track icons for the OP-XY

Two weeks after opening a project, what was on track 5? This puts a small line icon and a short
name under each track number, in the mixer and in the arranger. The selected track turns red.

It is an extension for [Open-XY](https://github.com/etcetc000/open-xy), the community firmware SDK
for the teenage engineering OP-XY (OS 1.2.1).

Three sets to choose from:

![Set 1, objects](images/set-1.png)
![Set 2, geometry](images/set-2.png)
![Set 3, sound](images/set-3.png)

Set 1 on the mixer's greys:

![Icons on the mixer's strips](images/mixer.png)

The scene and the bar playing:

![Scene 3, bar 23 of 64](images/bar.png)

## On the device

- **The icon picks itself** from the track's preset: its folder first, then words in its name
  (`kick`, `808`, `rhodes`, `choir`…). A sound no word tells gets a neutral synth icon and its
  preset's name.
- **To choose one yourself:** hold Shift and turn the fourth (white) encoder, on the mixer's M1 page
  or in the arranger. The choice is saved beside the project, in its `.oxy` file.
- **Settings:** COM → settings → **icons**, below *legal*. Encoder 3 picks the row, encoder 4 its value:

  | Row | Values |
  | --- | --- |
  | icons | off, 1 objects, 2 geometry, 3 sound |
  | text | off, type, preset |
  | arranger | off, icons, bar, or both |

- **bar** shows where you are on every screen, as `③ 23 / 64` in small text: the scene's number in a red
  ring, then the bar of the song while one is active, else of the scene. Stopped, it stays at the bar
  where playing starts. It goes in the lower left corner, or another place the screen leaves empty, and
  hides where there is none. On an installed machine's own screen it always shows, over the drawing if
  need be, on a small black ground. In the arranger, a text too long for a column goes without the ring.
- In the mixer, the volume and send bars end below the icons instead of running through them.

## Before you install

Unofficial and experimental: modified firmware can lose data or leave a device unusable. Back up your
projects first. No teenage engineering files are included here; you need your own OS file (`os.ldr`).

What has been tested: the icons, their text, the arranger's numbers, and the ring and bar on stock's
screens have run on one OP-XY, as part of a larger personal build. The bar on installed machines' own
screens passes its host tests but has not run on a device yet. Nor has this standalone version by itself.

## Build

Open-XY has no hooks for these screens yet, so `patches/` adds them to release `v0.0.8.9`.

```sh
git clone -b v0.0.8.9 https://github.com/etcetc000/open-xy.git
git clone https://github.com/etcetc000/open-xy-core-machines.git
git clone https://github.com/luisfmoreira83/opxy-track-icons.git
cd open-xy
git apply ../opxy-track-icons/patches/open-xy-0.0.8.9.patch
python sdk.py toolchain fetch
python sdk.py test --extension ../opxy-track-icons --firmware
python sdk.py kit --personal --stock-os <your os.ldr> --out ../kit \
    --machine ../open-xy-core-machines/machines/fm2op --extension ../opxy-track-icons
```

The builder needs at least one machine; add `--machine <folder>` for each one you want. Then open
`../kit/opxy-builder.html`, tick **Track icons** and build. `kit` also needs a Clang++ with wasm32
(`--preview-cxx <clang++>`); see Open-XY's `docs/toolchain.md`. Built on macOS (Apple silicon); not
tried on Linux or Windows.

The settings menu has room for one extension page, so this does not combine with another extension that
adds one, such as [opxy-tx6-mixer](https://github.com/luisfmoreira83/opxy-tx6-mixer).

## Files

- `extension.cpp`, `choices.h`, `track_icons.svg`: the extension, its choices and its settings page;
- `patches/open-xy-0.0.8.9.patch`: the SDK's part. `mixer_icons.hpp` tells and draws the icons,
  `extension_mixer.cpp` puts them on the two screens, `extension_page.cpp` is the settings page,
  `project_companion.cpp` saves the choices, `song_position.hpp` counts the bars;
- `tools/make_icons.py`: the icons' SVG paths, and the script that turns them into the firmware's data;
- `tools/preview.cpp`: draws the images above with the firmware's own code.

To change an icon, edit its path in `tools/make_icons.py` and write the result over
`sdk/platform/opxy-1.2.1/mixer_icon_data.hpp`.

## Credits

The icons are drawn in the spirit of Dieter Rams' work for Braun; neither is affiliated with this.
Built on Open-XY by its contributors (MIT). The labels are rasterized from
[Work Sans](https://github.com/weiweihuanghuang/Work-Sans) (SIL Open Font License 1.1, in `licenses/`).

MIT license, as Open-XY. Not affiliated with teenage engineering.
