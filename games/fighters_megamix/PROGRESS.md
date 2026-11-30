# Fighters Megamix: progress

Disc: *Fighters Megamix* (USA), MK-81073 V1.004 (1997-04-11). The main program is `1ST_READ.DAT`
(571,480 bytes, loaded at 0x06004000); everything else is in three big files (`FMM_DATA.DAT` 27.7 MB,
`MOV_DATA.DAT` 23 MB of movies, `SEL_DATA.DAT`) and 41 CD audio tracks.

## Status (2026-11-01, after the movie fix)

| | |
| --- | --- |
| Boot, title, mode select, character select | runs, on the own machine (no BIOS image, no emulator) |
| Arcade fights (rounds, replay, continue, game over) | runs; seen in headless screenshots only |
| Opening movie (title screen left alone ~11 s) | plays to its end, then the title and the attract fights; seen in headless screenshots (software and GPU renderers, compared with the reference build), not heard |
| Skipping the movie with Start | works: back to the title, then the mode select |
| Translated code | 16,025 blocks recorded (explorers, the idle loop, `movies/arcade_fight.txt`); the arcade movie and 14,000 frames of the idle loop (movie, attract fights, movie again) run 100% translated |
| `make check` | passes: `FRAMES=6000 MOVIE=games/fighters_megamix/movies/arcade_fight.txt`, and with no movie for 9,000 frames (through the opening movie and the restart after it) |
| Speed | ~195 fps headless (software renderer), one thread, M-series Mac |
| Platforms (2026-11-01) | macOS arm64 and x86_64 (Rosetta), Linux x86_64 (container and a Steam Machine, SteamOS) and Windows x64 (Wine): the release downloads give the Mac's state hashes for 3,000 frames of `movies/arcade_fight.txt`; the GPU renderer on the Steam Machine's Vulkan draws what the Mac's Metal does |
| Hand play, sound, window | **not tested by a person**: no one has played it, listened to it or seen it in a window |

## What it shares with Fighting Vipers

Megamix is built on Fighting Vipers' engine. Byte for byte the same (searched by the bytes of the code
each Fighting Vipers lift hashes; the constant pools differ), and replaced by the toolkit's shared C++
(`satrecomp/runtime/shared_lifts.h`, registered in `src/game.cpp`):

| Routine | Megamix | Fighting Vipers |
| --- | --- | --- |
| AM2 LoadFile | 0602DE3C | 06029B44 |
| AM2 ReadPads | 0602F168 | 0602BA24 |
| GFS Open / Start / Poll / Close | 060483BC / 06048664 / 060489D8 / 0604894C | 06044D78 / 06045020 / 06045394 / 06045308 |
| (GFS Fread: the game's own, see Sound below) | 06049270 | 06045C2C |
| CdPlay / CdSeek / GetCurStat | 06047F50 / 06048014 / 060479C8 | 0604490C / 060449D0 / 06044384 |
| PER SendCommand | 0605C458; the movie player's copy 060D4510 | 06058934 |

Also the same code, not replaced yet: TakeDamage (0x06012CE8 / 0x06012CEC, FV 0x060117D0 / D4),
InputTask (0x06016246, FV 0x06014C06), CountTimeTaken (0x06022B54, FV 0x06024D58). The start of
FightersTask (0x06010E60), RoundClock (0x06022AF8), InputStep (0x0601636C) and JudgeTimeUp
(0x06032F4C) match Fighting Vipers' first 24 bytes: the same routines, changed. These are where the
fight rules, the training mode and the readable rewrites will start: Fighting Vipers'
`fv.h`, `round.cpp`, `fight.cpp`, `fightinput.cpp`, `training.cpp` are the models.

Work RAM the shared routines found from their own code: pad state 0x06094910 (FV 0x060943A0); the name
of the file being loaded 0x060948F0, its error byte 0x060948F4; the peripheral library's work area
0x060FFF80 (the same as Fighting Vipers').

## Game facts

- **Sound in a fight**: before each fight the game reads its sound program and samples into sound RAM
  (0x25A00000 16 KB, 0x25A04000 140 sectors, then each fighter's and the stage's at 0x25A4A000, 0x25A59800,
  0x25A69000) through the file library's Fread, and waits there with its interrupts running while the
  drive reads. The shared Fread replacement read at once (nothing ran meanwhile), and the fight's sound
  effects stopped after "Round 1, Fight!", a hiss in their place (seen in the effects alone, with the CD
  music input switched off); the CD music went on. Fread is now the game's own, reading through the CD drive
  (2026-11-01): loading before a fight takes about two seconds longer.
- **Widescreen**: four of the engine's routines list the stages' panels (cages, fences, walls), each taking a
  panel only if its four corners are within a limit of the picture's middle (224 dots, 48 past the 4:3
  sides); the limit is loaded at 0x06020BC4 and 0x06020CD0 (shaped as Fighting Vipers' two) and at
  0x06021F76 and 0x060220E6. In Tokio's stage the fence is listed by the one at 0x06020CD0 (a limit of 60
  there takes the whole fence away); at 16:9 a panel at the right edge needed a limit of nearly 300. The
  fight's display is on NBG2 as in Fighting Vipers, but the title screen's text is on NBG2 in the same rows,
  so Fighting Vipers' split of those rows would cut the title's copyright line apart: the gauges wait for a
  "fight is on" flag (not found: the game's mode and fight state are not at Fighting Vipers' addresses).
  The replay clip after a knock-out is found, though: 0x060695DC == 2 and 0x06080B1C == 1 for its 320 frames in
  arcade and versus (Game::pillarbox keeps it in 4:3); the attract fights have no replay and the movie player's
  buffers hold other data there, so both words are tested.

- **Master/slave command queue** (the same scheme as Fighting Vipers): the master writes commands at
  [GBR+72] (GBR 0x060FFC00) and signals the slave by writing 0x21000000; the slave's loop is at 0x0605F464
  (table of handlers at 0x0605F4C0), it waits on its timer's input capture flag. The queue's start is at
  [0x0605DCE8]. The master resets the queue at 0x06060DEC.. and fills it straight after: sync point
  **06060DF0**. Without it: black screen after the title (the master waits for the slave at 0x0605B774
  forever).
- **Opening movie**: a second program at 0x060C0000-0x060E0000 (Duck TrueMotion, `MOV_DATA.DAT`, the
  movie starts at frame address 0x36A8). It has its own copies of the queue (reset at 0x060D6D74: sync
  point **060D6D78**), of the peripheral library (SendCommand 0x060D4510, pad data at [0x060D47F4]) and
  of a CD/file library that is a different build from the game's (it reads the volume descriptor, the
  directory and the movie through the drive; no lift yet). It hands the slave a job every vertical blank
  and needs the two CPUs side by side (`fine_slices = 060C0000-060E0000` in game.cfg; on the reference
  build `SATRECOMP_SHORT_SLICES=1`). Its main loop is at 0x060C211A; Start is tested at 0x060C0D08.
  The movie's clock (0x060E5AFC, 44,100 Hz) advances only when the sound driver's stream position (a
  word in sound RAM, from [0x25A00404] + 0xA0) moves, at 0x060C1180..0x060C1232.
- After the movie, or when it is skipped, the main program is started again (the SEGA logo).
- The save file `FIGHTERS_MM` (1,396 bytes, no checksum) is read to 0x0609FA00 at the start and kept there
  (the opening movie uses the area as a buffer). 0x0609FAA8: a longword, a bit per character or course
  unlocked (new file 0x07FF85FF; the select screens take all ones for all: 0x0603DE30, 28 characters
  instead of 20; 0x0603CB4C, 42 places instead of 35). The routine at 0x06037B58 adds what play earns:
  0x0609FB86 (started more than 28 times, 0x0609FA8C), 0x0609FB87 (0x0609FA80 past 5,039), 0x0609FB88,
  and bits of the word 0x0609FB02 (0x80, 0x600, 0x100, 0x40, 0x30) once every course is cleared
  (0x0609FB04 = 0x01FF) and counts are reached. 0x0609FB85 is read for character 16 (0x0603FEF0).
  The cheat "unlock_all" raises these (satrecomp `Game::saveUnlocks`); checked: character select shows all
  32, and the save file written is the same byte for byte as without it (arcade_fight, 2,600 frames).

## The music (2026-11-16)

- Tracks 2-42 are the game's music in the order of its own list of names (in high RAM at 0x0603DCD8 going down:
  YOU WIN 1 .. 4, YOU LOSE, CONTINUE, SELECTOR, LAST WAVE, AB2 CITY202, FV BAHN .. FV B.M., VF1 SARAH, KAGE, DURAL,
  VF2 LAU .. VF2 CHICAGO, VF3 JEFFRY, VF3 ADVERTISE, KIDS AKIRA, SONIC STAGE1/2, VIRTUA CITY, ROLLING START, RENT A
  HERO); each track's length fits its name. `src/game.cpp` RegisterSongs.
- Play-track routine 0x0602DBAC (r4 first track, r5 last, r6 mode; calls the CD library's CdPlay). The stage's music
  is chosen at 0x0602DC98: the stage number at 0x060E1005, times 8, into the table at 0x06082024, whose first
  halfword is the track (33 stages; stage 30 shares track 11 with stage 0).
- Fighting Vipers' discs have the same recordings of the Vipers' stage music, longer: Megamix tracks 11-19 are the
  US disc's (MK-81041) tracks 7-15 and the Japanese disc's (GS-9101) 9-17, the same from the start (found by
  cross-correlating the tracks: 0.8-0.97 at the same offsets). Megamix's are cut at 78-94 seconds, the Vipers' run
  141-176.
- Virtua Fighter 2's discs have the VF2 stages' arcade music, the same recordings at full length (138-217 s; here
  79): Megamix 23-34 (Lau, Sarah, Shun, Pai, Lion, Jeffry, Kage, Jacky, Wolf, Akira, Dural, Chicago) are VF2 USA
  (MK-81014) tracks 28, 21, 32, 22, 23, 24, 25, 26, 29, 31, 27, 30 (correlation 0.8-1.0; VF2's start about 2 s
  sooner). Japan, Europe and Korea have the same track lengths (the archive's file sizes), so the disc is known by
  its header's title. VF2's tracks 2-13 (77-100 s) matched nothing here (its own arrangements, by the look of it).
  Megamix's VF1, VF3, Sonic, Kids and other tracks are on neither disc.
- `SATRECOMP_LOG_MUSIC=1` prints every track asked for.

## The modes and their options (2026-11-28)

Features of the category "Modes" (src/modes.cpp, issue #33): the size of a team in Team battle, a random stage in 1P
mode, the stage of Survival, the computer's outfit. They write the game's own variables where the game has just
chosen them: the routine that sets a fight up (0x06044D28) is noted when it runs (a lift that lets the game's own code
go on), and the choice is written at the end of that frame, before anything loads from it. With every option off nothing
is written (checked: the state hashes of an arcade, a Team battle and a Survival movie, 12,000 frames each, are the
same as the build without the options).

- **Mode**: 0x060E1002: 1 1P (arcade), 2 Survival, 3 VS, 4 Team battle, 5 Training (0 in the attract mode; written
  at 0x060378BC by the mode select). 0x060E1001: 1 when the computer has the second place, 3 for two players.
- **Fighters of a fight**: 0x060E103C / 0x060E103D player 1's / player 2's character; 0x060E1040 / 0x060E1041 their
  outfit (0-3; the character select's button picks it: A is 0, C is 1; 4 and over load forever). 0x060E1005 the stage.
- **Characters**: 28 bytes each at 0x06081CA0: halfwords four model numbers (+0), four texture numbers (+8) (one
  pair for each outfit; a pair that repeats an earlier one is the same look: Tokio's outfit 3 is his 0; most characters
  have two or three outfits, a few four), four more files (+16: motions, moves, voices, one not known), the stage (+24,
  its low byte) and a type (+26). (Read from 0x06081CB8 it looks like stage first: that is the stage of one entry
  followed by the next entry's models.) All 75 distinct (character, outfit) pairs were loaded and
  looked at.
- **The fight setter** 0x06044D28 (r8-r13 and PR pushed first; the stage of Survival is not set here): by the mode it
  sets the stage: Survival nothing (the stage stays what Survival's start put there), Team battle the next of the list the
  start made (0x06095B50, read by the index at 0x0608C33C), VS the stage of the options (0x0609FB58), 1P mode the stage of
  the opponent's character (the entry's second byte); and an outfit that is not the other fighter's, if both have the same
  character (0x060E1040 / 41 flipped with 1).
- **Stages**: 0-32 all load and play (checked one at a time in Survival and 1P mode). 0-15 are the ones with a wall
  round them (the Team battle's "With wall"), 16-31 "Without wall" (the picks of its random stage are these two
  groups' stages, table 0x060821A0), 32 a stage of its own (not in either group). A stage is unlocked when the bit of
  the unlock word 0x0609FAA8 that its entry of 0x0608E574 names is set (the game's own test: 0x06053110 shifts r4 left
  by r5); the options draw from the unlocked ones of 0-31, not the one the game chose.
- **Random numbers**: the game has a linear congruential generator (0x0605B73C, state at 0x060FFF3C: GBR+828).
  The options only read it, mixed with a counter of their own that steps every frame (kept in the save state).
- **Survival**: its start (0x06043094) puts the stage at 0x0609FB64 (9, Wolf's cage, in the save file's area) in
  0x060E1005 and clears 0x06095C80; each fight after goes through the fight setter, which leaves the stage. Open
  stages work: all of 12-31 were played as Survival (3 minutes, the player walking back the whole time) with no hang
  or end of the run. There is no ring-out on any stage seen (a fighter who goes back and back stops at an invisible
  wall on the open ones), so Survival does not depend on the cage. The option "Survival stage" gives Wolf's (as
  the game), a random one at every fight, or each opponent's own.
- **Team battle** (0x0603E000-0x06044E00): while the teams are chosen (0x06095B28 is 1) each player has 8 places
  at 0x06095B10 (player 2's from 0x06095B19, a terminator 0x20 after each row; 0x20 is an empty place; the place the
  count is at holds the character under the cursor), the count of places picked at 0x06095B2E (player 2's 0x06095B2F;
  the computer's is always 8) and the outfit of each place at 0x06095BC0 (9 for each player). A pick raises the count,
  a cancel lowers it and takes off the last; 8 is "all filled, OK?" and 9 "OK pressed" (0x060402A8 and 0x060402F0 test
  against 8 and 7). The computer's team is made one place for each of player 1's. At OK the game counts the places
  that are not 0x20 (0x0603EBF6): the sizes 0x06095B30 (player 1) and 0x06095BDB (player 2). The fights: the
  winner stays and the loser's team sends the next (0x06043B28): 0x06095B35 / 0x06095B22 the index of player 1's /
  player 2's fighter, 0x06095B26 / 0x06095B27 player 1's / player 2's wins; a team with no places left has lost
  (the index against its size). The "Team battle size" option makes a team of N places by raising the count to 8 when
  the Nth is picked and keeping the places past the Nth empty (including the computer's), so that the game counts N
  places: 1 to 8 were played to the result, with player 1 winning and losing, and two players.
- `movies/team_battle.txt`: Team battle against the computer: picks, OK, stage and life, the fights (player 1 loses
  them). `--settings` with `team_size = 5` (3 places: the list of the choices, 8 first) plays 3 against 3.

## Open problems

None known in what has been run. The SCU DSP is used only by the real BIOS's start-up (48,925 instructions),
not by the game.

## Fixed: the opening movie (2026-11-01)

Two toolkit faults, both in satrecomp PR 9:

1. **The movie froze after 71 frames.** It streams `MOV_DATA.DAT` through the CD drive and reads ahead
   until the drive's 200-sector buffer is full. satrecomp's drive then stopped reading for good (still
   "playing"); a real drive goes on when sectors are taken out. (The movie's clock follows the sound
   driver's stream position, which looked like the cause at first; it was only waiting for data.)
2. **The slave CPU crashed when the movie ended or was skipped.** The main program clears the movie player
   away (memset at 0x0605BCD0) while the slave is still waiting in the player's loop (0x060D6274, polling
   its timer's input capture flag); the clock change (SMPC 0E) switches the slave off a moment later. On
   the hardware the slave's loop is in its own cache, which the master's writes do not reach. The
   toolkit now models that for a loop a CPU keeps going round (`CachedLoop`). (The reference build worked
   only with a BIOS image because the real BIOS turns the slave's cache on and Ymir models the cache.)

## Debugging notes

- `movies/arcade_fight.txt`: Start taps from frame 400 to the mode select, then A (arcade mode, fights).
- A short script to make a movie: Start at 400, 440, 480, 520 (title to mode select); Down once for each row (Survival, VS, Team battle,
  Training); A; the pad's buttons are the bits of the movie's second column (Right 0x8000, Left 0x4000, Down 0x2000, Up 0x1000,
  Start 0x0800, A 0x0400, C 0x0200, B 0x0100). `SATRECOMP_PEEK=addr,addr` prints those longwords whenever one changes;
  `SATRECOMP_NO_BLOCKS=1 SATRECOMP_WRITERS=lo-hi` lists who writes a range.
- `SATRECOMP_CD_TRACE=1` lists the drive's commands on the own machine too.
- The reference build (`make setup SATRECOMP_REFERENCE=...`, `make ref`) with
  `--bios <image> --cpu interp` and `SATRECOMP_NO_LIFTS=1` is the original game, cycle exact.

## Export pictures and the Japanese disc (2026-11-16)

Compared with the Japanese release (GS-9126 V1.001, Redump "Fighters Megamix (Japan)"): the same roster and the same
CD music except track 42 (Rent-A-Hero's theme: the Japanese one has a centred layer, its vocals; the American its
backing); FMM_DATA.DAT is laid out differently (blocks moved), and four of the 30 ending pictures were changed for
the American release (11 Honey's "Taste of Honey", 17, 18 Rent-A-Hero's with the credit for the sung theme, 22
Dural's); the American program calls Honey "CANDY"; the Japanese disc alone has OMAKE___.LZH (13 bonus pictures,
1024x768 JPEG) and READ__ME.DOC (the staff's notes). About 1,000 more blocks of FMM_DATA differ, not looked into.

src/pictures.cpp: the endings' pictures from the table of (blocks, first block) word pairs in 1ST_READ.DAT
(0x06081C46: the run of 112-block entries; American from block 10070, Japanese from 9670), each 512x224 16-bit
with the picture in the left 352; the Japanese ones that differ as "-japan"; the LZH archive's files (src/lzh.cpp:
-lh0-/-lh5-, CRC-16 checked) as they are. 30 from the American disc, 47 with both. game.cfg names the Japanese disc
(extra_disc_product), so the launcher finds it beside the American one.
