# Cabinets, frontends and the command line

How to start the game without its launcher's window (from a command, a shortcut, or a frontend such as LaunchBox), and
how to run it on a cabinet without a mouse.

## Straight into the game

Give the launcher program `--play`. The launcher's window does not open: the
game starts straight away, with the settings, controls and disc image the launcher has for it.

| System | Command |
| --- | --- |
| Windows | `fighters_megamix-launcher.exe --play` |
| macOS | `"/Applications/Fighters Megamix.app/Contents/MacOS/fighters_megamix-launcher" --play` |
| Linux | `./fighters_megamix-launcher --play` |

- **Open the launcher normally once first**, and choose your disc image there. Without one, the command says so instead
  of starting the game.
- **Full screen**: switch on Full screen on the launcher's Game tab, or add `-- --fullscreen` to the command. What
  comes after `--` goes to the game: `fighters_megamix-launcher.exe --play -- --fullscreen`.
- **Quitting the game ends the command too**, so a frontend comes back by itself. In a Windows batch file, use
  `start /wait "" fighters_megamix-launcher.exe --play` to wait for it.
- In a frontend, add the game with `fighters_megamix-launcher.exe` as the program and `--play` as its parameters.
- Start it this way, not with the game's own program (`fighters_megamix.exe`): that one does not have the launcher's
  settings unless it is told them.

## A cabinet without a frontend

On the launcher's **Game** tab, the **Start up** card has:

- **Open with the computer**: the launcher opens when you sign in.
- **Launcher full screen**.
- **Start the game**: set it to Play, and the game starts full screen as the launcher opens. Quitting it comes back to
  the launcher.
- **Restart and shut down**: adds both to the in-game menu (its System tab) and to the launcher.

## Arcade controls that are a keyboard

An encoder that the computer sees as a USB keyboard works. Set the game's controls to the keys it sends on the
launcher's **Controllers** page, for both players. The launcher and the in-game menu have keys of their own, which cannot
be changed, so the encoder has to send these as well:

| To | In the launcher | In a game's menu |
| --- | --- | --- |
| Move | arrows | arrows |
| Choose | Space or Enter | Space or Enter |
| Go back | Esc (to the tabs) | Backspace |
| Change tab | Esc, then left and right | up to the tabs, then left and right |
| Open or close the menu | | Esc or F1 (and Tab, if no control uses it) |

So a stick that sends the arrows, a button that sends Space or Enter and one that sends Esc are enough:

- **To leave a game**: Esc, up past the tabs to the row at the top of the menu, then **Quit game**, chosen twice (the
  second press confirms).
- **To close the launcher** (when it is full screen): Esc, then right past the last tab to the X.

An encoder that the computer sees as a gamepad needs nothing set for the menus: Start and Select (Back) together open
the in-game menu.
