# PaperPlane menu, MinUI style

A fork of [PaperPlane's menu](https://github.com/PaperPlaneOS/paperplane-menu) with the look of
[MinUI](https://github.com/shauninman/MinUI), and some of its philosophy: black screen, bold white names, one white pill,
and nothing else. It is less a theme than a simpler presentation layer on top of PaperPlaneOS. It runs on PaperPlane v0.2.0,
and is made for the Anbernic RG40XX V.

**[Install](#install)** · **[Less on the screen](#less-on-the-screen)** · **[What changed](#what-changed)** · **[Build it yourself](#build-it-yourself)**

| | |
| --- | --- |
| ![Systems](minui/screenshots/systems.png) | ![Games](minui/screenshots/games.png) |
| ![Settings](minui/screenshots/settings.png) | ![Appearance](minui/screenshots/appearance.png) |
| ![Recent games](minui/screenshots/recent.png) | ![Wi-Fi](minui/screenshots/wifi.png) |
| ![Files](minui/screenshots/files.png) | ![A list of choices](minui/screenshots/choice.png) |

The pictures are the menu itself, drawn on a PC with made-up games and networks.

Some of the colours to choose from, as background and accent; any two go together:

| | |
| --- | --- |
| ![Gruvbox Dark, One Dark Green](minui/screenshots/colours/gruvbox-dark_one-dark-green.png)<br>Gruvbox Dark, One Dark Green | ![The same in Settings](minui/screenshots/colours/gruvbox-dark_one-dark-green_settings.png)<br>The same in Settings |
| ![Synthwave '84, Synthwave Pink](minui/screenshots/colours/synthwave-84_synthwave-pink.png)<br>Synthwave '84, Synthwave Pink | ![Synthwave '84, Synthwave Cyan](minui/screenshots/colours/synthwave-84_synthwave-cyan_settings.png)<br>Synthwave '84, Synthwave Cyan |
| ![Catppuccin Mocha, Catppuccin Mauve](minui/screenshots/colours/catppuccin-mocha_catppuccin-mauve.png)<br>Catppuccin Mocha, Catppuccin Mauve | ![Dracula, Dracula Purple](minui/screenshots/colours/dracula_dracula-purple.png)<br>Dracula, Dracula Purple |
| ![Nord, Nord Frost](minui/screenshots/colours/nord_nord-frost.png)<br>Nord, Nord Frost | ![Tokyo Night, Tokyo Night Blue](minui/screenshots/colours/tokyo-night_tokyo-night-blue.png)<br>Tokyo Night, Tokyo Night Blue |
| ![Rosé Pine, Rosé Pine Rose](minui/screenshots/colours/rose-pine_rose-pine-rose.png)<br>Rosé Pine, Rosé Pine Rose | ![Ayu Dark, Ayu Gold](minui/screenshots/colours/ayu-dark_ayu-gold.png)<br>Ayu Dark, Ayu Gold |
| ![Solarized Light, Solarized Cyan](minui/screenshots/colours/solarized-light_solarized-cyan.png)<br>Solarized Light, Solarized Cyan | ![Gruvbox Light, Gruvbox Yellow](minui/screenshots/colours/gruvbox-light_gruvbox-yellow.png)<br>Gruvbox Light, Gruvbox Yellow |

A name too long for its row scrolls while selected:

![A long name scrolling](minui/screenshots/scrolling.gif)

## What it runs on

Made for the Anbernic **RG40XX V** on PaperPlane **v0.2.0**. The look is drawn for 640x480 screens; at other sizes the menu
falls back to the theme alone. Other 640x480 devices with the same H700 chip may work, but I haven't tried them.

## Install

1. Download `minui-style.zip` from the [releases page](https://github.com/moonanon/paperplane-menu-minui/releases) and unzip
   it onto the card your games are on, so its `Roms` folder joins the one already there.
2. On the device, open **Ports** and run **Install MinUI Style**. It takes a few seconds and shows nothing while it works;
   if it can't install, PaperPlane shows an error.
3. Power the device off and on, then choose **Settings > Appearance > Theme > MinUI Style**.
4. Power it off and on once more. Some of the changes don't show until you do.

**To go back**, run **Remove MinUI Style** from Ports, then power the device off and on.

**Before updating PaperPlane**, run Remove MinUI Style: this menu is built from v0.2.0 and may not suit a newer version.

<details>
<summary>What the installer does, and if something goes wrong</summary>

It copies the menu to `PaperPlane/dev/pp-menu` and the theme to `PaperPlane/themes/minui-style` on the system card, and adds
`pp_dev=1`, PaperPlane's own switch for running a menu from the card, to `/boot/extlinux/extlinux.conf`. The untouched file
is kept beside it as `extlinux.conf.orig`. It refuses to run on another chip or another PaperPlane version.

What it printed is in `PaperPlane/logs/ports`. If the menu crashes three times in a row, PaperPlane shows its text menu.
Deleting `PaperPlane/dev/pp-menu` from the card on a computer also brings the normal menu back.

</details>

## Less on the screen

A theme changes how the menu looks. This also changes how much of it there is:

- **Lists are only names.** Box art, video previews, ratings, years and descriptions are not drawn, even if you have them.
- **Names are plain.** SNES, Genesis, PlayStation: [the full list](#what-changed) is below.
- **Settings that do nothing here are hidden:** Font, Text size and the two for preview videos.

Everything underneath is still PaperPlane: the emulators, saves, Wi-Fi, Bluetooth, Ports and the rest of Settings. Your box
art and videos stay on the card, and choosing another theme brings them and the hidden settings back.

Pictures still show in two places, where they are the point: Recent games shows where you left each game, and the
screensaver plays your game videos if you have any (**Settings > General > Screensaver delay** turns it off).

## What changed

- MinUI's font (BPreplay Bold), and a pill that fits the selected name.
- Six big rows a page, with no title bar. A name too long for its row scrolls while selected.
- Clock, Bluetooth, Wi-Fi and battery in one dark pill; button hints in pills at the bottom.
- The same look in Settings and everything under it: Wi-Fi, Bluetooth, Files, Scraper, Recent games and the rest.
- Colours of popular terminal schemes in **Settings > Appearance**, in any theme: Catppuccin, Dracula, Nord, Gruvbox,
  Solarized, Tokyo Night, Rosé Pine, One Dark, Ayu and Synthwave '84. **Background** and **Accent colour** are chosen
  separately; "Default" is MinUI's black, with the selected name in the text's own colour.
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

## Build it yourself

You need git, a C compiler, and Docker or Podman. On a PC you also need arm64 emulation (`qemu-user-static`).

```sh
sh minui/build.sh     # writes out/device-h700/pp-menu
sh minui/package.sh   # writes out/minui-style.zip
```

## Known issues

- Names in Japanese, Chinese or Korean use PaperPlane's own font, as BPreplay has no such characters.

## Credits

- **[PaperPlane's menu](https://github.com/PaperPlaneOS/paperplane-menu)**, by its authors, is what this is built on and most
  of the code. [Its README](https://github.com/PaperPlaneOS/paperplane-menu/blob/v0.2.0/README.md) covers its features, box
  art and video files, and its own build and tests; the developer documentation is in [`docs/`](docs/README.md).
- **[MinUI](https://github.com/shauninman/MinUI)**, by Shaun Inman, is where the look and the idea come from. None of its code
  or artwork is included; the icons here are drawn from scratch.
- **BPreplay Bold**, the font, is by Magenta and George Triantafyllakos.
- **The colour schemes** are the work of the Catppuccin, Dracula, Nord, Gruvbox, Solarized, Tokyo Night, Rosé Pine, One Dark,
  Ayu and Synthwave '84 projects, some shades adjusted so that they read here.

This is an unofficial project, not affiliated with PaperPlane or MinUI.

## Licences

The code is GPL-3.0-or-later, as PaperPlane's menu is ([LICENSE](LICENSE)). The theme file is CC0. BPreplay Bold is under the
SIL Open Font License ([OFL-BPreplay.txt](minui/font/OFL-BPreplay.txt)). Third-party components are listed in
[THIRD_PARTY.md](THIRD_PARTY.md); some that PaperPlane's full build can include, such as the Snes9x core and the Art Book Next
theme, are for non-commercial use only.
