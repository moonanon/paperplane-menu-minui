# MinUI Style for PaperPlane

A small fork of [PaperPlane](https://paperplane.gg)'s menu, with a theme to go with it, that gives it the look of
[MinUI](https://github.com/shauninman/MinUI): black screen, bold white names, one white pill, and nothing else. The rest of
PaperPlane is untouched.

| | |
| --- | --- |
| ![Systems](screenshots/systems.png) | ![Games](screenshots/games.png) |
| ![Settings](screenshots/settings.png) | ![Appearance](screenshots/appearance.png) |
| ![Recent games](screenshots/recent.png) | ![Wi-Fi](screenshots/wifi.png) |
| ![Files](screenshots/files.png) | ![A list of choices](screenshots/choice.png) |

The pictures are the menu itself, drawn on a PC with made-up games and networks.

## What you get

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

## How it works

PaperPlane themes can change colours but not the shape of the selection, the list font or the system names. So this is a
fork of the menu itself, on the `minui` branch, from v0.2.0. Nearly all of the look is in `src/core/mui.inc`. It takes over
only while the theme in `minui/theme` is the chosen one; other themes look as they always did, apart from the new system
names.

## What it runs on

Made for the Anbernic **RG40XX V** on PaperPlane **v0.2.0**. The look is drawn for 640x480 screens; at other sizes the menu
falls back to the theme alone. Other 640x480 devices with the same H700 chip may work, but I haven't tried them.

## Install

1. Download `minui-style.zip` from the [releases page](https://github.com/moonanon/paperplane-menu-minui/releases) and unzip
   it onto the card your games are on, so its `Roms` folder joins the one already there.
2. On the device, open **Ports** and run **Install MinUI Style**. It takes a few seconds and shows nothing while it works;
   if it can't install, PaperPlane shows an error.
3. Restart, then choose **Settings > Appearance > Theme > MinUI Style**.

**To go back**, run **Remove MinUI Style** from Ports and restart.

**Before updating PaperPlane**, run Remove MinUI Style: this menu is built from v0.2.0 and may not suit a newer version.

<details>
<summary>What the installer does, and if something goes wrong</summary>

It copies the menu to `PaperPlane/dev/pp-menu` and the theme to `PaperPlane/themes/minui-style` on the system card, and adds
`pp_dev=1`, PaperPlane's own switch for running a menu from the card, to `/boot/extlinux/extlinux.conf`. The untouched file
is kept beside it as `extlinux.conf.orig`. It refuses to run on another chip or another PaperPlane version.

What it printed is in `PaperPlane/logs/ports`. If the menu crashes three times in a row, PaperPlane shows its text menu.
Deleting `PaperPlane/dev/pp-menu` from the card on a computer also brings the normal menu back.

</details>

## Build it yourself

You need git, a C compiler, and Docker or Podman. On a PC you also need arm64 emulation (`qemu-user-static`).

```sh
sh minui/build.sh     # writes out/device-h700/pp-menu
sh minui/package.sh   # writes out/minui-style.zip
```

## Known issues

- Text size does nothing in this theme.
- Names in Japanese, Chinese or Korean use PaperPlane's own font, as BPreplay has no such characters.

## Licences

The code is GPL-3.0-or-later, as PaperPlane's menu is ([LICENSE](../LICENSE)); the theme file is CC0. PaperPlane's
menu belongs to its authors. BPreplay Bold is by Magenta and George Triantafyllakos, under the SIL Open Font License
([OFL-BPreplay.txt](font/OFL-BPreplay.txt)).

The look is Shaun Inman's MinUI's. No MinUI code or artwork is included; the icons here are drawn from scratch. This is an unofficial
project, not affiliated with PaperPlane or MinUI.
