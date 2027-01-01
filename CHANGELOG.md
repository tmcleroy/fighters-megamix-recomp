# Changelog

## Unreleased

- **Windows: a log saved from the launcher is shown in its folder.** Explorer opened Documents instead, and the file, in Downloads, looked lost.
- **Cathode shader** (Shader): Jeffrey Wilbur's slot-mask TV from [nativeshvc](https://github.com/jeff-strutb/nativeshvc). Scanlines
  widen as they brighten, colors keep their brightness, and dithered shadows turn see-through.
- **CRT output on Linux** (X11: a CRT on Batocera, say): the game makes its own mode at the Saturn's exact rate as it starts, as on
  Windows, and puts the desktop back at the end. CRT picture works there too. Before, it only took a mode the system listed.
- **Launcher: IP addresses are hidden** on the Online page until you turn on **Show IP addresses**.
- **Overlay text** (Display): what an online match writes over the game (the names, the score, the ping and the input delay) in
  Small, Medium (the usual), Large or Extra large letters, with a dark outline, so they read on a CRT too. The match's code to
  give is as large as fits. The Frame time graph's numbers are larger too.
- **CRT DOS shaders** (Shader): three of Retro Crisis' presets, a sharp computer monitor made for a 4K screen: clean, dirty
  (softer, the colours bleeding) and with scanlines.
- **Save states made before this version don't load**: what a state holds has changed.
- **The in-game menu in your own colours**: a cog beside Resume opens eight themes and every colour of the menu, each set on
  a colour wheel or typed as red, green and blue or hex. **Export theme** writes them to a JSON file, which works in any of
  these ports; to import one, put it in the `menu_themes` folder or drop it on the open menu.
- **Android TV**: the app is listed among a TV's apps, with a picture of its own.
- **Mono sound** (Sound): left and right played together, the same in both ears, so that with one earbud in nothing is
  missed. Recordings stay stereo.
- **The game's program opened directly** (not from the launcher) plays with the launcher's saved disc and settings. If the
  disc is missing, the launcher opens its setup page.
- **The sticks can be given to any action**: each way of the right stick, and of the left one, in the launcher's
  Controllers page and in the game's own Set up buttons. The right stick was not heard at all. A way of the left stick
  given to something does that alone, so a stick can be turned a quarter for a screen held upright.
- **A controller's layout set up in the launcher works in the game**: Set up buttons (Controllers) was kept for the
  launcher alone, so the game played the controller as if it had not been set up. The layout keeps the right stick now
  too (one saved before has none: Reset to default, or set it up again). An arcade stick the system knows only as a
  joystick plays as well, as it did in the launcher.
- **Frame time graph** (off by default): how long this machine works on each frame, as bars against the time the game's own
  screen gives one, in the top right corner: green with time to spare, yellow, then red at the line where frames begin to
  drop.
- **A red close button in the launcher**, always at its top right: with a gamepad, Right along the tabs gets to it. It was
  there only in full screen, and not in Steam's game mode, so a gamepad alone could not close the launcher.
- **Custom music volume** (Sound): how loud a custom soundtrack plays beside the game's effects and voices, from 100% down to
  off, changed as you play and kept in the settings. It is on top of any `volume` in `soundtrack.ini`.
- **Text and UI scale** in the launcher, and the launcher and menu in Korean.

## 0.4.0

- **Online play with rollback**: host or join from the launcher's new Online page (a match's code, the lobby, an
  invitation or an address). Both games start from the beginning with the host's saves and match settings; your own
  picture, sound and controls stay yours. The router is asked for a forward, and a relay is the last resort. The
  game's own online service is in `online/`. Widescreen is the host's for both. In a match, Esc opens a small menu
  over the game, which goes on for both players: your own picture, sound and touch rows, Mute and Leave match. When the
  two copies differ in their discs (the Japanese disc beside one only), the message says which.
- **Quit to launcher, one key or button**: the launcher's Controllers page has a new row for it, empty until you give it
  one. Pressed, the game quits at once and the launcher is back, as the menu's Quit game does.
- **The mouse pointer hides while it is still**: two seconds after it last moved, in the game; it comes back as soon as
  the mouse moves, and stays while the menu or the CRT picture adjustment is open.
- **Launcher: messages from the developer**: news about the port (online play being down, say) in a strip like the new
  version's, with Dismiss until the launcher is next opened, or for good with "Do not show again". Read from GitHub when
  the launcher opens, with the update check, and switched off with it.
- **Start up** (the launcher's Settings tab): open the launcher with the computer, open it full screen, and start a game
  full screen as soon as it opens; quitting the game comes back to the launcher. With Restart and shut down on, the
  game's menu has a System tab with Restart the computer and Shut down the computer, in red, each asking for a second
  press, and the launcher has the same buttons. While full screen the launcher has a close button (an × at the right
  of the top bar, and "Close the launcher" at the foot of the Sidebar layout).
- **Card size** (the Library's Filter & Sort): Small, as the game cards were, Medium or Large.

### Fixed

- **A variable-refresh (VRR) screen flickered with the launcher open**: the launcher now draws every frame of the
  screen while it is in front, where it rested at a few frames a second until the mouse moved.
- **A black window with a shader on, once the picture or the menu grew past a size**, on PCs whose graphics driver
  forces antialiasing (an override in the NVIDIA control panel): the picture is now drawn to the window, never copied,
  which such a window refuses at any size but its own.

## 0.3.1

- Android: shaders at full speed. With any Display page shader on, a phone dropped frames (a Retroid Flip 2): the
  game waited for the GPU each frame before going on. The shader's drawing now has a thread of its own, the picture
  shown as soon as it is drawn, no frame later (satrecomp #40).
- The OSSC shader drew a widescreen or stretched picture thin: it squeezed a picture already its shape to 4:3 again
  (satrecomp #40).

## 0.3.0

- The in-game menu is sharp with a Display page shader on: it was drawn at the Saturn's own resolution and blown
  up, blurry (satrecomp #39).
- **Arcade monitor**: a CRT of 15 kHz, a TV or an arcade monitor, set on the launcher's Settings tab (CRT output: Off,
  TV or Arcade monitor; CRT screen: Auto, or which screen). The game goes full screen on the CRT in a mode of 240 lines
  at the Saturn's own rate, 2560 x 240 at 59.826 Hz, made by Switchres as the game starts on Windows (CRT Emudriver,
  no modes to install), else a mode the system lists. A 224-line picture sits in its middle and a high-resolution one
  goes on the same lines, so the screen never changes mode for it. Synced to the screen with a frame delay, the menu
  compact; CRT picture in the menu (Display > Arcade monitor) sets the picture's size and place on the CRT. More in
  [docs/PICTURE.md](docs/PICTURE.md#arcade-monitor). Toolkit at satrecomp (crt-simple).
- **An icon**: MIX in tall arcade lettering, blue at the top turning red at the bottom, between three blue bars above and three red bars below (the two casts it mixes). On macOS, Windows, Linux and Android, on the game's window and the
  launcher's, beside the name in the launcher's top bar and at the left of the in-game menu's top row.
- **The in-game menu in tabs, and a launcher that shows only what is set before the game starts.** Back, Save state,
  Load state, Slot, Reset game, Quit game and Resume stay in a row at the top; every option is under one of the tabs
  Game, Display, Sound, Online, Training, Modes, Stage, Cheats and Capture (the empty ones are hidden). LB/RB (or Q/E)
  change tab, X (or Delete) puts an option back as the Enhanced preset has it, and an option changed from that is
  marked. The launcher has a Settings tab (Pure or Enhanced, and the window's size; every other option is in the
  in-game menu, and what you change there stays that way), and the game's tile shows the picture it left on
  quitting. Toolkit at satrecomp (menu-tabs).
- Android touch controls: a layout editor (Controls page of the menu, Edit touch
  layout): move and resize each button and the stick, set how strong the pad shows, saved on the device. The Controllers
  page's Menu button text says what applies on a phone.
- Mode options (the Features page and the menu's Modes page): the size of a team in Team battle (8 down to 1), a
  random stage for every fight in 1P mode, a choice of stage for Survival (Wolf's cage as before, random, or each
  opponent's own), and the computer in a random one of its outfits in 1P mode and Survival. All off, the game is
  exactly as before.
- Widescreen: the replay clip after a round's knock-out is shown in 4:3 with black at the sides, as the game made it; the fights
  themselves stay wide.
- Which controller is which player: the launcher's Controllers page gives each connected gamepad Automatic, Player 1,
  Player 2 or Not used. On a Steam Deck, set its own controls to Not used and two gamepads plugged into it play each
  other. With nothing chosen, gamepads go to the players in the order they were connected, as before.
- The launcher's Game page has a link to the Discord server under Play: find players for a match, tell us what to fix
  or add, hear about new versions first. In the in-game menu, Reset all options asks "Are you sure?" first.

## 0.2.1

- .chd disc images: the game, the launcher's disc check and picker, the custom soundtrack's other discs and the Android app read a
  `.chd` file as well as a `.cue` with its `.bin` files. A `.chd` holds every track in one file, the music's too (an
  `.iso` has only the data track, so no music). libchdr's license is in the download's licenses folder.
- The in-game menu is laid out as in the other recomp ports: Display and Game first, Speed and Mute on the Game
  page (with Cheats, Sound and Pictures under it), and a new **Reset all options** (every option back to the
  Enhanced preset, and full speed). Speeds from 1/8 to 8x. The mouse works the menu; held arrows repeat;
  the gamepad's Guide button opens it (Back alone no longer does; Start and Back together still do). **P** pauses
  and **O** goes on a frame (F4 and F8 still do), **F12** saves a screenshot.
- Toolkit at satrecomp 0756c55.

## 0.2.0

- Android: an app for ARM64 phones and tablets, Android 9 and later (`FightersMegamix-android.apk`). Touch controls beside
  the picture (a stick, the buttons and their pairs, Start and Menu) hide while a gamepad is used; Back opens the
  in-game menu. The disc is chosen with Android's picker, its .cue and all its .bin files at once, and copied into
  the app's folder. Played on a Pixel 9, widescreen and high resolution included (the GPU renderer no longer asks
  for GPU features it doesn't use, which Mali GPUs like the Pixel's lack).
- Export pictures writes PNG files instead of JPEG: each picture exactly as the Saturn shows it (the Japanese
  disc's bonus pictures are still the JPEG files it holds). Pictures exported before stay as they were; export
  again for the PNG files.
- Toolkit at satrecomp 9616b00.

## 0.1.0-beta.5

- A custom soundtrack (the Features page, under Sound; issue #17): a *Fighting Vipers* or *Virtua Fighter 2* Saturn
  disc image put in the soundtrack folder gives their stages their full-length music (the Vipers' nine, VF2's
  twelve, as the arcade game has them); your own music files, named after the songs, play in place of any.
  `songs.txt` in the folder says what plays for each song. [docs/SOUNDTRACK.md](docs/SOUNDTRACK.md).
- Save states made by earlier versions can no longer be loaded (the toolkit's save states now keep the music's place).
- Export pictures (in-game menu, Game → Pictures): the 30 ending pictures as JPEG files, and with the Japanese disc beside yours
  (Fighters Megamix (Japan), found by the launcher) its four original ending pictures that the American release
  changed and the 13 bonus pictures from its OMAKE archive; to the pictures folder in your files, which Show pictures
  folder opens.
- The winner's close-up after a fight (issue #13): the camera looked too high, the winner's head at the
  bottom of the screen. The game draws that shot in double interlace (twice the lines), which the GPU renderer
  drew at twice its height; it is drawn at its height now, as the software renderer and the Saturn draw it.
- Music carries on between rounds (an option on the Game page, on in the Enhanced preset): the stage's music
  plays through the whole fight instead of starting again at every round.
- Reset game at the bottom of the in-game menu: the game starts again as when switched on; your saves are kept.
- Toolkit at satrecomp 67a5fd4.

## 0.1.0-beta.4

- Sound effects in fights (issue #8): after the opening movie had played, or been skipped, fights had only
  the music. The game waits a set number of reads for its sound driver to take a request and then turns
  effects off for good; the machine answered those reads faster than a Saturn, so the wait ran out. Reads of
  the sound chip now take as long as on the hardware. Toolkit at satrecomp 2086530.

## 0.1.0-beta.3

- Unlock everything (a cheat on the Features page): every character, Mr. Meat and Palm Tree among them, every
  course and the extra options, without playing for them. The game is shown its save with them unlocked; the
  save kept is your own, so with it off the game has what you have unlocked. From the next start or reset.
  Toolkit at satrecomp a7b9c65 (save unlocks).
- Sound effects in fights: they stopped after "Round 1, Fight!", a hiss in their place, while the music went
  on. The file library's Fread is the game's own again, reading through the CD drive (the toolkit's
  replacement read at once, and the game loads its sound through it); loading before a fight takes about two
  seconds longer.
- Widescreen: the stages' cages and fences reach the picture's edges (they ended a little past the 4:3
  picture's sides). The gauges stay in the middle for now.
- README: screenshots (a fight in 16:9 and in 4:3, the character select, the launcher).
- README: a short section per feature, with the picture and the launcher in docs/PICTURE.md and docs/LAUNCHER.md.

## 0.1.0-beta.2

- The opening movie plays (it froze on its first frames), and skipping it with Start works (it crashed);
  the attract loop goes round. Toolkit at satrecomp's fix for both.

## 0.1.0-beta.1

- First release: Fighters Megamix boots, its menus work and arcade fights play on satrecomp's own machine,
  with Fighting Vipers' file, CD music and controller routines (shared in the toolkit). The opening
  movie freezes on its first frame (games/fighters_megamix/PROGRESS.md).
