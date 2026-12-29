# Fighters Megamix Recomp

**[Join me on Discord](https://discord.gg/cyVJBEgvbE)**

An unofficial native PC port of *Fighters Megamix* (Sega AM2, Sega Saturn, 1997) for macOS, Linux, SteamOS and
Windows, made by static recompilation on [satrecomp](https://github.com/tmcleroy/satrecomp), the toolkit made for
the Fighting Vipers port.

> **Early work.** The game starts, its menus work and fights play to the end, all on the toolkit's own machine with
> no emulator. The opening movie plays and can be skipped. Nothing has been tested by hand yet.

![A fight in 16:9 at the window's resolution](docs/screenshots/widescreen.jpg)

**No game files are included.** You need a disc image you made from your own *Fighters Megamix* (USA) disc. No
Saturn BIOS is needed.

The game's SH-2 code is translated ahead of time into C++ and compiled into the program, where it runs on
satrecomp's own machine: its own video renderer, sound chip, CPUs and hardware, and its own stand-in for the BIOS.
**No emulator is part of the program.** Megamix is built on Fighting Vipers' engine, and the routines the two games
share (file loading, CD music, the controllers) are replaced by the same C++ in both.

## Online play

Play someone on another computer, with **rollback**: host from the launcher's Online page and give the other player
the code it shows, or find a match in the lobby, or send an invitation. Both games start from the beginning with the
host's saves and settings; each player keeps their own picture and controls. Your router is asked to let the game
through, as Fightcade does.

## The picture

- **High resolution**: polygons drawn by your graphics card at the window's resolution, not the Saturn's.
- **Widescreen**: 16:9, with more of the arena at the sides. It works in the fights seen so far; the other screens
  have not been checked in it.
- **The display your way**: sharp, whole-pixel or smooth scaling, 4:3 or square pixels, the window's size, and
  RetroArch's CRT and scanline shaders.
- **Arcade monitors and CRT TVs**: one setting (CRT output) and the game goes full screen on the CRT in 240 lines at
  the Saturn's exact 59.826 Hz, synced to it with a frame delay. On Windows and Linux (X11) the mode is made as the game starts with
  Switchres, as GroovyMAME does: on Windows, CRT Emudriver is all it needs.

| | |
| --- | --- |
| ![A fight at the window's resolution, 4:3](docs/screenshots/fight.jpg) | ![The character select](docs/screenshots/select.jpg) |

**[More about the picture →](docs/PICTURE.md)**

## Everything else

- **A custom soundtrack**: drop your *Fighting Vipers* or *Virtua Fighter 2* Saturn disc image in its folder and their
  stages play their full-length music, or use your own music files, in place of the disc's short loops
  ([more](docs/SOUNDTRACK.md)).
- **Save states**: nine slots, from the menu, F5 / F9 or a gamepad button of your choice, each slot labelled with its time and picture ([keys](docs/LAUNCHER.md#keys-while-playing)).
- **Run-ahead**: what you press seen a frame or two sooner, the game running exactly as without it
  ([more](docs/LAUNCHER.md#run-ahead)).
- **Unlock everything**: every character, course and extra option without playing for them, your own save kept as
  it is ([more](docs/LAUNCHER.md#unlock-everything)).
- **Mode options**: smaller teams in Team battle, a random stage in 1P mode, Survival on other stages, and the computer
  in its other outfits ([more](docs/LAUNCHER.md#mode-options)).
- **Controls**: a gamepad or the keyboard for two players, every button changeable, and buttons pressed together on
  one key ([more](docs/LAUNCHER.md#controllers)).
- **A PC that only plays**: the launcher can open with the computer, full screen, straight into a game, and restart or
  shut the computer down from the game's menu, so a stick is all it needs (the launcher's Start up card).
  It also starts by itself from a command or a frontend ([more](docs/CABINET.md)).
- **Updates** in the launcher, and a **portable mode** that keeps everything beside the program
  ([the launcher](docs/LAUNCHER.md)).
- **A training mode** is planned, like Fighting Vipers' ([docs/ROADMAP.md](docs/ROADMAP.md)).

## Installing

Download the file for your system from the [releases page](../../releases), then:

| System | File | Then |
| --- | --- | --- |
| macOS 13 or later, Apple silicon or Intel | `FightersMegamix-macos.zip` | Unzip and open **Fighters Megamix.app**. It isn't notarized: the first time, right-click it and choose **Open** (or allow it under System Settings, Privacy & Security). |
| Linux x86_64, SteamOS (Steam Deck, Steam Machine) | `FightersMegamix-linux-x86_64.tar.gz` | Unpack and run `fighters_megamix-launcher`. On SteamOS, do this in Desktop Mode, and use the launcher's **Add to Steam** to have it in Game Mode. |
| Linux ARM64 (aarch64) | `FightersMegamix-linux-arm64.tar.gz` | Unpack and run `fighters_megamix-launcher`. |
| Windows 10 or later, x64 | `FightersMegamix-windows-x64.zip` | Unzip and run `fighters_megamix-launcher.exe`. Windows warns about an unknown publisher the first time: choose **More info**, then **Run anyway**. |
| Android 9 or later, ARM64 phones and tablets | `FightersMegamix-android.apk` | Open it on the phone and allow installing from where you opened it. In the app, choose the disc's .chd file, or its .cue file and all its .bin files together: they are copied into the app's folder. |

In the launcher, drop your disc image's `.chd` or `.cue` file on the window (or choose it), choose **Settings** and
**Controllers** as you like (or leave them), and **Play**. The launcher checks that the image is the release this
port is made from (USA, `MK-81073`, V1.004) and remembers where it is; it never copies, moves or changes it.

The disc image must be one you made from a disc you own. This project can't help you find game files, and requests
for them are closed. Where your settings and saves are kept: [docs/LAUNCHER.md](docs/LAUNCHER.md#your-files).

## Controls

Keyboard: arrows, Z / X / C for guard, punch and kick, Return for Start; on a gamepad, the d-pad or left stick and
the lower buttons. While playing, **Esc**, **F1**, the gamepad's Guide button, or Start and Back together open the
menu (its "Quit game" row is how you leave), and **F11** switches full screen. [docs/LAUNCHER.md](docs/LAUNCHER.md#controllers) has the whole
layout and every key.

## Status

| | |
| --- | --- |
| The game | Boot, title, mode select, character select and arcade fights (rounds, replay, continue, game over) run; the opening movie plays to its end and can be skipped. Seen in screenshots taken with no window, not yet played, heard or watched in a window by a person. |
| Platforms | macOS (Apple silicon, and Intel under Rosetta), Linux x86_64 (also a Steam Machine on SteamOS) and Windows x64 (under Wine): the release downloads replay a recorded fight to the same state as the Mac. |
| Android | ARM64 phones and tablets, Android 9 and later, with touch controls (movable and resizable) beside a gamepad's. The disc is chosen with Android's picker. Played on a Pixel 9, widescreen included, and in the Android emulator. |

[games/fighters_megamix/PROGRESS.md](games/fighters_megamix/PROGRESS.md) says what is native, what is known about
the game, and what is still open; [docs/ROADMAP.md](docs/ROADMAP.md) has what is planned.

## Building from source

See [docs/BUILDING.md](docs/BUILDING.md). In short, on a Mac with Xcode's command line tools, CMake, Ninja,
Python 3 and SDL 3:

```sh
cp "/path/to/Fighters Megamix (USA)."* disc/     # your own disc image (.cue and its .bin files)
make && make record ARGS="--frames 6000"        # translate what the game runs
make app                                         # build/fighters_megamix/Fighters Megamix.app
```

[docs/TOOLKIT.md](docs/TOOLKIT.md) explains how the port is made.

## Feedback and contributing

Please [open an issue](../../issues) for bugs, crashes, glitches or ideas, with your system, your controller and
which features were on. [CONTRIBUTING.md](CONTRIBUTING.md) has the rules for code, the first of which is that
nothing from the game ever goes in the repository.

## License

GPL-3.0-only (see [LICENSE](LICENSE)). Third-party code is listed in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

This project is not affiliated with, endorsed by, or sponsored by Sega. *Fighters Megamix* and *Sega Saturn* are
trademarks of Sega Corporation.
