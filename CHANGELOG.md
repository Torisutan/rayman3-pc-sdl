# Changelog

## v0.1.3 (2027-01-01)

- The options have a page Video: full screen, size of the picture and renderer, changed without a new start, in the five languages of the game.
- New players start in full screen, in the size of their desktop. Settings that are already there stay.
- Widescreen: the score stands at the left edge of the screen and the life bar at the right one; a photo fills its frame in the album.

## v0.1.2 (2027-01-01)

- Packages for 64-bit ARM (Linux): AppImage, folder and `.deb`.
- Widescreen: menus, texts, score and life bar keep their shape in the middle of a screen wider than 4:3, and videos are no longer cut off ([DEVIATIONS.md](docs/DEVIATIONS.md)). The size is the line `Gli_Mode` in `Ubi.ini`: `Gli_Mode=Desktop` is full screen in the size of the desktop, `Gli_Mode=0 - 1600 x 900 x 32` a window, with `1` in front full screen. The game has no menu for it yet.
- Fast monitors: the game no longer runs too fast at 210 Hz and more, its speed is the same at every rate from 60 Hz, the black bars of cutscenes go away above 100 Hz, and keys and stick react as at 60 Hz ([BUGS.md](docs/BUGS.md), 123 to 126). All are errors of the original, and in v0.1.1.

Known limits:

- Nobody has played it through yet; most of it was tested by programs: recorded sessions and the beginning of every level.
- Fast monitors were only simulated, and widescreen was looked at in the beginning of the levels, the pause, the options and the album. `Gli_Mode=Desktop` was not tried on Windows.
- On Linux it was only tested on virtual screens and, for ARM, on a small ARM machine; the sound of the 64-bit programs has not been listened to.
- The menu shows the names of keys, not of gamepad buttons.

## v0.1.1 (2027-01-01)

- The game no longer ends at the start when the folder `videos` or the video of the start is missing; the original does ([BUGS.md](docs/BUGS.md), 122).
- 64-bit programs for Windows x64 and Linux x86_64, beside the 32-bit ones. In all 61 levels they show the same pictures, except the secret code in the credits, which is random.
- RecompLauncher: `recomplauncher.json` names the 64-bit programs too, and Play opens the game itself.
- Can be built for 64-bit ARM (Linux): all 61 levels run there, with the same pictures except that code. No download for it yet.
- The Windows zips are built by GitHub from the public source, like the Linux packages.

Known limits: those of v0.1.0, except that there are 64-bit programs now. Their sound has not been listened to yet.

## v0.1.0 (2027-01-01)

The first release: Rayman 3: Hoodlum Havoc (PC, 2003) with a current engine, 32 bits, for Windows and Linux. It plays the data of your own copy of
the game (GOG release) and should look, sound and play like the original.

- **Windows 10 and later without extra installs**: no setup program, no CD check, no DirectX 8, no `binkw32.dll`. The game asks once for the folder
  of the installed game, which is only read.
- **Linux**: AppImage, plain folder and `.deb`.
- **Renderers**: Vulkan 1.3, or OpenGL 3.3 where Vulkan cannot begin. Alt+F11 changes it in the game. Both were compared with Direct3D 8 in all 61 levels.
- **Gamepads** have the layout of the original Xbox release, with vibration; stick and directional pad work in the menu, A enters, B goes back.
- **Settings and saved games** are in the user's folder; those of the original game are copied once.
- **Crashes and other errors of the original fixed**: [docs/BUGS.md](docs/BUGS.md).

Known limits:

- Most of it was tested by programs: recorded sessions and the beginning of every level. Nobody has played it through yet.
- On Linux it was only tested on virtual screens, without a real graphics card and without listening to the sound.
- The downloads are 32-bit programs. A 64-bit one for Linux x86_64 can be built from the source; in tests it shows the same pictures.
- No widescreen and no higher frame rates yet; the menu shows the names of keys, not of gamepad buttons.
