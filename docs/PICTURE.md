# The picture

## High resolution

The polygons are drawn by your graphics card at the window's resolution instead of the Saturn's. It's a switch on
the launcher's first page, on unless you switch it off (off: the original's resolution). On Linux and Windows it
needs a Vulkan driver.

## Widescreen

**16:9**, with more of the arena at the sides. It's a switch on the launcher's first page, and on the in-game menu's
Display page while playing (from the next frame). It needs high resolution, and is off unless you switch it on.

It works in the fights seen so far, the stages' cages and fences reaching the picture's edges; the other screens
have not been checked in it. The gauges and names are not moved out to the picture's edges yet, as Fighting
Vipers' are ([ROADMAP.md](ROADMAP.md)).

![A fight in 16:9 at the window's resolution](screenshots/widescreen.jpg)

## Display

The Display page (in the launcher and the in-game menu) says how the picture fits the window or screen. The first
choice of each is how the port always drew it.

| Row | Choices |
| --- | --- |
| Scaling | Sharp, as large as fits; Whole pixels, as tall as a whole number of the Saturn's lines fits, with a border round it; Smooth (with high resolution off, the Saturn's picture softened up to the size) |
| Picture shape | 4:3, as a television showed it (16:9 in widescreen); Square pixels, each pixel as wide as it is tall, a little wider; Fill, the whole window or screen |
| Shader | Off, or one of RetroArch's shaders (below) |
| Window size | 3x the Saturn's 240 lines, or 2x to 6x (the window can be made any size by dragging its edges) |

Full screen is a switch on the launcher's first page, and **F11** while playing.

## Shaders

The picture through one of RetroArch's shaders, by [librashader](https://github.com/SnowflakePowered/librashader),
at the Saturn's own resolution:

- **CRT**: a curved television. **CRT Lottes** and **CRT Guest**: flat screens, sharp and bright. **CRT Royale**: the
  closest to a real screen's glass, and the slowest. **CRT Light**: lines and a faint mask, for a slow computer.
- **Scanlines**: light, strong, as an OSSC draws them, or dark.
- **xBRZ** and **ScaleFX**: the pixels' edges made smooth lines and curves.
- **Your own**: the first RetroArch slang preset (`.slangp`) in a `shaders` folder beside the game's settings.

The picture's shape stays as set, and the menu is drawn over the picture without the shader.

## Arcade monitor

For a CRT of 15 kHz: a TV (through an RGB or component converter) or an arcade monitor. On Windows that's
[CRT Emudriver](http://geedorah.com/eiusdemmodi/forum/viewtopic.php?id=295) with EDID emulation on the CRT's output, and
nothing else: no modes to install with VMMaker. Elsewhere, a desktop of 15 kHz on that screen. Set on the launcher's
Settings tab, under **Arcade monitor**, so a mode the monitor can't take is never chosen while playing.

- **CRT output**: *TV* or *Arcade monitor* (the ranges the mode is made within: Switchres's `generic_15` for a consumer
  TV, `arcade_15` for a standard-resolution arcade monitor). The game goes full screen on the CRT:
  - On Windows, [Switchres](https://github.com/antonioginer/switchres) (GroovyMAME's) makes a super resolution of 240
    lines at exactly the Saturn's rate when the game starts, 2560 x 240 at 59.826 Hz, adds it to the driver's modes and
    switches the CRT to it; at the end the desktop's mode comes back. The monitor blends the 2560 columns so each of the
    Saturn's comes out the same width.
    On Linux it does the same on an X11 desktop (Batocera, say), with XRandR.
  - Where Switchres can't (macOS, a Wayland desktop, or a driver that won't take new modes), a mode the system lists: a super
    resolution of 240 lines, else 320 x 240, within 5 Hz of the Saturn's rate; else the CRT's desktop as it is, the
    picture scaled into it.
  - Always 240 lines, as the Saturn's own signal is the same in every mode: a picture of 224 lines is shown in the
    middle of them, its lines one for one, and a high-resolution or interlaced one (704 x 448) on the same lines, so
    the screen never goes dark for a change of mode. Only a change of the Saturn's dot clock (its 320-dot modes run at
    59.763 Hz) has the mode made again, which takes a second: the opening movie is in 320 dots, so as it starts and
    as it ends.
  - In such a mode the game runs one frame for each of the screen's refreshes, with a frame delay: each frame's controls
    read and its picture made as late before the refresh as it can be (Windows; the log's "sync to the screen" line
    says the delay and the rate measured).
  - The in-game menu is drawn compact on it, on the Saturn's own pixels. Turn Widescreen off with it.
- **CRT picture** (in the menu, Display > Arcade monitor; Windows or Linux on X11, with the CRT output on): the picture's size and place
  on the CRT, set on the CRT itself. A test grid takes the game's place, its very edges marked: the d-pad (or the
  arrows) moves the picture, the shoulders (or Q and E) make it narrower or wider, X (or Delete) puts it back to 0, A
  (or Enter) keeps it and B (or Esc) puts back what it was. It changes the mode's own timings, as GroovyMAME's geometry
  does, so the picture is never scaled. Kept for every game on the computer (`crt.ini` in recomp's own folder), the
  other recomp ports too.
- **CRT screen**: *Auto* finds the CRT: the screen whose desktop has 576 lines or fewer (480i, say), else the main one.
  Or the main screen, or the second, third or fourth in the order the system lists them.
