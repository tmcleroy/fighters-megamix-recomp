# The launcher, the controls and the menu

## Its pages

![The launcher: your disc image, the display's switches, Play](screenshots/launcher-game.png)

The **first page** has your disc image (drop its `.cue` file on the window, or choose it), the display's switches
(full screen, high resolution, widescreen) and **Play**. The launcher checks that the disc image is the release this
port is made from (USA, `MK-81073`, V1.004) and remembers where it is; it never copies, moves or changes it. On
SteamOS, **Add to Steam** puts the game in Game Mode.

The **Settings** page has Pure or Enhanced and the window's size: the launcher shows only what has to be set before the game starts. Everything else (run-ahead, the [picture's options](PICTURE.md), a [custom soundtrack](SOUNDTRACK.md), a cheat) is in the in-game menu (Esc), where it can be tried on the picture, and stays as you set it.

### Unlock everything

A cheat in the in-game menu (its Cheats tab): every character (Mr. Meat and Palm Tree too), every course
and the extra options, without playing for them. The game is shown its save with everything unlocked, and the save
kept is your own, so with it off the game has what you have unlocked. It takes effect when the game next starts or is
reset.

### Mode options

The Features page (or the menu's Modes page) has options for the game's modes:

- **Team battle size**: 8 (as the game), or 7 down to 1 fighters in a team. Pick that many on the team screen
  and the game asks for OK; the computer's team is as big. (Both players' teams are, with two players.)
- **Random stage**: every fight in 1P mode is on a stage picked at random (one you have unlocked), not the
  opponent's own.
- **Survival stage**: Wolf's cage, as the game has it; a random stage at every fight; or each opponent's own stage.
- **Random CPU outfits**: in 1P mode and Survival the computer's fighter wears one of its outfits, picked at random.

### Run-ahead

Off, 1 frame or 2 frames (the menu's Game tab): what you press is seen that much sooner, with
the game running exactly as without it. It takes two or three times the processor.

## Controllers

Every key and gamepad button can be changed per player on the launcher's **Controllers** page, for two players. The
usual layout:

| Saturn pad | Keyboard | Gamepad |
| --- | --- | --- |
| Directions | Arrows | D-pad or left stick |
| A / B / C (guard, punch, kick) | Z / X / C | The lower buttons |
| X / Y / Z | A / S / D | The shoulders and the top button |
| L / R | Q / E | Triggers |
| Start | Return | Start |

The Controllers page also has **Punch + kick**, **Guard + punch**, **Guard + kick** and **Guard + punch + kick**:
buttons pressed together, held as one. They have no key or button until you give them one.

## Keys while playing

| Key | What it does |
| --- | --- |
| **Esc**, **F1**; the gamepad's Guide button, its left stick's click, or Start and Back together | Opens and closes the in-game menu |
| **F11** | Full screen |
| **F5** / **F9** | Save / load a state in the slot; **F6** / **F7** the slot before and the next |
| **F2** / **F3** | Set a reset point / go back to it (a gamepad's right stick's click does both) |
| **P** (or **F4**) / **O** (or **F8**) | Pause / go on one frame |
| **-** / **=** | Slower / faster: 1/8 to 8x |
| **F12** | Screenshot, to `screenshots/` in your files |

The **in-game menu** stops the game while it is open, laid out in tabs as in the other recomp ports. Along the top:
**Back**, save and load a state (nine slots), the slot, **Reset game** and **Quit game**, which is how you leave (Esc
only closes the menu). Under them, the tabs: **Game** (the speed, mute, the game's options, Pictures, the reset point,
and **Reset all options**: every option back to the Enhanced preset, and full speed), **Display**, **Sound** and
**Cheats**. Q and E (LB and RB) change tab; Delete (X) puts the option chosen back as the Enhanced preset has it, and
an option changed from that is marked. Up and down choose a row (held, they go on); Enter or A
changes it or goes into a page; Backspace or B goes back a page; left and right change a row with several values.
The mouse works it too: point at a row, click, and the right button goes back.

## Updates

The launcher checks for a new version when it opens (its Updates card has the switch) and can update itself in
place: it downloads the new version for your system, checks it and every file that changed against the release's
list, and only then puts them in place; if anything goes wrong nothing is changed. Your settings, saves and save
states are kept. A beta is offered newer betas and releases; a release only releases.

## Your files

Settings, saves and save states are kept in your user folder:

| System | Folder |
| --- | --- |
| macOS | `~/Library/Application Support/Fighters Megamix/` |
| Linux, SteamOS | `~/.local/share/Fighters Megamix/` |
| Windows | `%APPDATA%\Fighters Megamix\` |

Delete it to start over. Your disc image is only ever read.

**Portable mode**: to keep them beside the program instead (on a drive you carry), put an empty file named
`portable.txt` beside the launcher (on macOS, beside the app, not inside it). They then go in a `user` folder there.
The first time, if your user folder already has them, the launcher offers to copy them over; nothing is taken from
your user folder. Take `portable.txt` away and the launcher uses your user folder again; nothing is moved either way.
The folder has to be one you can write to, or the launcher says so.

## Exporting the pictures

**Export pictures** (in the in-game menu, **Game → Pictures**) writes the game's ending pictures as PNG files (352 by 224, exactly as the
Saturn shows them). With your Japanese disc image (Fighters Megamix (Japan)) in the same folder as the American one, or a
folder in it, it also writes the four ending pictures the American release changed, as they were (named `-japan`),
and the Japanese disc's 13 bonus pictures (1024 by 768 JPEG files, as the disc has them). They go to the `pictures` folder in your files: on a Mac
`~/Library/Application Support/Fighters Megamix/pictures`, or wherever the launcher's Game page says under YOUR
FILES (its **Show** button opens it). **Show pictures folder**, on the same page, opens it too.
