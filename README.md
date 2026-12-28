# PaperPlane menu, MinUI style

A fork of [PaperPlane's menu](https://github.com/PaperPlaneOS/paperplane-menu) with the look of
[MinUI](https://github.com/shauninman/MinUI): black screen, bold white names, one white pill, and nothing else. It runs on
PaperPlane v0.2.0, and is made for the Anbernic RG40XX V.

**[How to install it](minui/README.md#install)**: unzip onto the card, run one thing on the device, restart.

| | |
| --- | --- |
| ![Systems](minui/screenshots/systems.png) | ![Games](minui/screenshots/games.png) |
| ![Settings](minui/screenshots/settings.png) | ![Appearance](minui/screenshots/appearance.png) |
| ![Recent games](minui/screenshots/recent.png) | ![Wi-Fi](minui/screenshots/wifi.png) |
| ![Files](minui/screenshots/files.png) | ![A list of choices](minui/screenshots/choice.png) |

The pictures are the menu itself, drawn on a PC with made-up games and networks.

A name too long for its row scrolls while selected:

![A long name scrolling](minui/screenshots/scrolling.gif)

## What changed

- MinUI's font (BPreplay Bold), and a pill that fits the selected name.
- Six big rows a page, with no title bar and no box art. A name too long for its row scrolls while selected.
- Clock, Bluetooth, Wi-Fi and battery in one dark pill; button hints in pills at the bottom.
- The same look in Settings and everything under it: Wi-Fi, Bluetooth, Files, Scraper, Recent games and the rest.
- Plainer system names:

| PaperPlane | Here |
| --- | --- |
| Nintendo (NES) | NES |
| Super Nintendo | SNES |
| Mega Drive | Genesis |
| Mega-CD / Sega CD | Sega CD |
| 32X | Sega 32X |
| PS1 | PlayStation |
| PC Engine | TurboGrafx-16 |
| Neo Geo Color | Neo Geo Pocket Color |
| WS, WSC | WonderSwan, WonderSwan Color |
| Watara SV | Supervision |
| PICO-8 (fake-08) | PICO-8 |

In the code: nearly all of the look is in [`src/core/mui.inc`](src/core/mui.inc), with small hooks in `ui.c`, `draw.c`,
`chrome.c` and `layout.c`; the names are in `systems.c`. The look is drawn only while the MinUI Style theme is chosen, on a
640x480 screen; the names change in every theme.

This is an unofficial fork, not affiliated with PaperPlane or MinUI. No MinUI code or artwork is included. Licences:
[minui/README.md](minui/README.md#licences).

---

*The original README follows.*

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset=".github/readme/logo-dark.svg">
    <img src=".github/readme/logo-light.svg" alt="PaperPlane menu" height="64">
  </picture>
</p>

<p align="center">
  <a href="#features">Features</a> &nbsp;·&nbsp;
  <a href="#box-art-and-video-previews">Box art and video</a> &nbsp;·&nbsp;
  <a href="#build">Build</a> &nbsp;·&nbsp;
  <a href="#test">Test</a>
</p>

The game menu of PaperPlane, a fast-booting custom firmware for small Linux handhelds. It is a static C program that
lists systems and games and launches them in RetroArch, and PSP games in standalone PPSSPP. One `pp-menu` binary runs
on every PaperPlane device: it detects the chip at start-up, and Settings shows only what the device has. PaperPlane
(`../paperplane`) builds the images. What's new in each release is in
[PaperPlane's changelog](https://github.com/PaperPlaneOS/paperplane/blob/main/CHANGELOG.md).

## Screenshots

<table>
  <tr>
    <td><img src=".github/readme/screenshots/hangar-grid.png" alt="Hangar - Grid theme"></td>
    <td><img src=".github/readme/screenshots/art-book-next.png" alt="Art Book Next theme"></td>
  </tr>
  <tr>
    <td><img src=".github/readme/screenshots/cart.png" alt="Cart theme"></td>
    <td><img src=".github/readme/screenshots/pixel.png" alt="Pixel theme"></td>
  </tr>
</table>

## Features

| Feature | Where |
| --- | --- |
| Systems and games lists, list or grid, accent colours, dark or light backgrounds | Main screen, Settings |
| Themes: Hangar - List, Hangar - Grid, Art Book Next, Pixel, Cart | The first start, then Settings > Appearance > Theme |
| Box art and video previews | Files beside the games on `GAMES` |
| Screensaver: the games' clips full screen after a delay with no key; A plays the game shown | Settings > General |
| Resume into game; RetroArch's menu with F+X | In a game |
| Hotkeys: save and load state, fast forward, state slot, FPS, Switch game, D-pad as stick | Settings > Hotkeys |
| Recent games: the last 20 games, resumed where they were left | Fn/Menu on the main screen or a game list; Fn/Menu+Select in a game |
| PSP games in standalone PPSSPP (the default) or RetroArch | Settings > PSP emulator |
| File manager, Wi-Fi, SSH, file transfer, time zone, input test | Settings |
| Bluetooth controllers and HDMI output | Allwinner H700 devices |
| Ports (PortMaster) | Every device |

## Technical overview

- **Program:** C, one static binary linked against musl, about 600 KB.
- **Drawing:** software rendering with NEON to the framebuffer or KMS; no GPU needed.
- **Media:** box art and video previews are decoded by `pp-media`, a separate helper built on FFmpeg 8.0's
  decoders, so the menu stays small.
- **Response:** under 30 ms from a key press to the screen, and back in the menu about 25 ms after a game exits
  (A10 Mini V4).

## Box art and video previews

Files go beside the games on `GAMES`, named after the game's file without its extension:

| What | Where | Example for `Roms/gba/Advance Wars (USA).gba` |
| --- | --- | --- |
| Box art | `boxart/<game>.png` or `.jpg` | `Roms/gba/boxart/Advance Wars (USA).png` |
| Preview clip | `video/<game>.mp4` | `Roms/gba/video/Advance Wars (USA).mp4` |

`.media/` and `.videos/` are used when `boxart/` and `video/` have no file. Pictures: PNG or JPEG, best under about
1000 pixels a side. Clips: MP4 with H.264 video (Main or Baseline profile) and AAC audio; 320 x 240 at up to 30 fps
is recommended. Settings: "Show preview video" and "Play preview audio", both on by default. The screensaver plays the
same clips, from each system's own folder, full screen (Settings: "Screensaver delay", 2 m by default, and
"Screensaver sound", Off by default).

Settings are saved in `GAMES/PaperPlane/settings.txt`, RetroArch's in `GAMES/PaperPlane/retroarch.cfg`, and a log
of each boot in `GAMES/PaperPlane/logs/` (the newest 100 are kept).

## Layout

| Path | Contents |
| --- | --- |
| `src/` | The menu and `pp-media`, the box art and clip decoder |
| `art/icons/` | Source of the system icons |
| `themes/` | Theme data |
| `kit/` | The theme kit's files (`scripts/make_theme_kit.py` packs the kit download) |
| `frontend/` | Files installed with the menu: start script, RetroArch configuration templates |
| `third_party/` | Pinned upstream sources (`pins.json`) |
| `scripts/` | Build scripts |
| `tests/` | Host tests |

## Build

The developer documentation is in [`docs/`](docs/README.md), and how to contribute in
[`CONTRIBUTING.md`](CONTRIBUTING.md).

Requirements: as in PaperPlane's `README.md`, with PaperPlane's checkout beside this one (`../paperplane`, or set
`PAPERPLANE_BASE`). Images are built from PaperPlane: `tools/make_image.sh --device <name> paperplane` runs this
repository's `scripts/frontend.sh` and sets everything it needs. Output goes to `out/`. Each program and generated
file the frontend packs has a stamp beside it in `out/` saying what it was built from (`scripts/buildstamp.py`):
`scripts/frontend.sh` builds a stale one again before packing, and the packer refuses programs built from another
commit.

Run directly, `scripts/frontend.sh build` and the RetroArch tests need PaperPlane's Mesa and glvnd builds, given by
settings with no default: `MESA_TARBALL` (Mesa install tarball), `GLVND_DIR` (glvnd run-time files) and
`GL_BUILD_DIR` (glvnd build files); some package tests also need `GAMES_LIBS` (the games library set's `root/`) and
`MESA_INSTALL` (Mesa install tree). A script that needs one stops and names it.

## Theme preview

```sh
python3 tools/theme_preview.py path/to/theme [--size WxH ...] [--all-sizes] [--text normal|large|both] [--watch]
```

Converts a theme folder for each screen size and draws its main screens with the host build: a report and a contact
sheet in `out/preview/<theme id>/index.html`. `python3 -I scripts/make_theme_kit.py` makes the theme kit download
(`out/kit/paperplane-theme-kit-<version>.zip`): the tool with the sources it builds from on its first run, and
`kit/`: a starter theme, a fuller example, the key reference (`kit/theme-keys.md`) and the theme spec for AI
assistants (`kit/theme-spec.md`), the last two made by `python3 -I scripts/gen_theme_docs.py` from the converter's
key table.

## Test

```sh
sh tests/run_suites.sh --tier fast
sh tests/run_suites.sh --tier full
```

The full tier needs the five settings above. Run it on its own, not beside a build or another test run.

## Licence

The menu is licensed under GPL-3.0-or-later; see `LICENSE`. Third-party components, including RetroArch and the cores,
are listed in `THIRD_PARTY.md`. PaperPlane's kernel patches, device trees and U-Boot changes stay under GPL-2.0, and its
patches to other projects follow those projects' licences (PaperPlane's README). The Snes9x, PicoDrive, FinalBurn
Neo and ParaLLEl N64 cores and the Art Book Next theme are for non-commercial use only;
`PP_NONCOMMERCIAL=0 sh scripts/frontend.sh build quick` builds without them.
