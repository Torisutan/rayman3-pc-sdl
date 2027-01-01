# Handoff, 2027-01-01

Where the work stands for whoever goes on, and what is not written elsewhere. Rules of work: [LOOP.md](LOOP.md); plan and findings: [PLAN.md](PLAN.md);
tools: [TOOLS.md](TOOLS.md).

## State

- Newest release: **v0.1.3** (video options in the game, full screen from the start, score and life bar at the edges of a wide screen).
  `main` holds nothing unreleased but documents.
- The features planned for players are done: packages for Windows and Linux (x86, ARM), widescreen, fast monitors, options of the port.
- All builds of GitHub are green, no count of `tools/trim.py` has risen.

## Checked for v0.1.3

- Windows, 64 bits: 62 recordings (the start of all 61 levels and the session `moves`) against v0.1.2, Vulkan, 4:3: 52 equal, the other ten are levels that vary by
  themselves. 32 bits: twelve recordings, ten equal, the other two (`intro_20`, `moves`) vary by themselves.
- Page Video: in the menu with the release files of both Windows versions; in a level with builds of `main`, Vulkan and OpenGL; full screen by hand on one Windows
  machine and on Linux on an invisible screen; the texts of all five languages looked at.
- Linux: AppImages for x86_64, i686 and aarch64 and the folders for x86_64 and aarch64 reach the title screen. On the x86 machine OpenGL took over where Vulkan was asked for.

## Not checked

- A whole game: nobody has played it through.
- A real monitor above 60 Hz, sound of the 64-bit programs by ear, a real screen on Linux, a real gamepad on Linux.
- The folder for 32-bit Linux and the `.deb` packages with the game.
- The life bar of a boss on a wide screen (it stays in the middle), and the moment in the game at which a script takes a photo: a test build took the photo instead.
- RecompLauncher with a real download.

## Open

- Old points of PLAN.md without a box ticked: functions of the ledger that `symbols.py` does not confirm, the remaining sums and sines, clang in the sweep of all levels.
- Ideas, none begun: names of gamepad buttons in the menu, light per pixel, shadows. Reflections on water are drawn only in full screen, as in the original; the renderers could do it in a window too.

## Traps

- Levels vary by themselves, the original too. Before a difference is a finding, play each program ten times or more and compare the sets of pictures. Seen so far:
  `fact_40`, `fact_50`, `fact_55`, `flash_10`, `flash_30`, `intro_17`, `intro_20`, `knaar_10`, `knaar_70`, `menu_00`, `moor_00`, `moor_19`, `sk8_*`, `staff`, `swamp_60`,
  `tower_20`, `wood_50`, `moves`. Some only in 1 run of 20.
- `tools/ref/run.py` reads addresses from `Rayman3.map` beside the program. A program with another build's map dies with c0000005. The harness keeps a copy for each slot.
- A level run needs the keys of `keys-intro.txt`, or it stays at the title. A log written while levels load shows the start menu first: make sure that it says something about the level.
- Python has to be started with `-I`: `tools/warnings.py` and `tools/types.py` have the names of Python's own modules.
- Heat and circles on water are in the code, but no texture of the game uses them.

## A release

1. Date in CHANGELOG.md, version in README.md, commit, tag `vX`, push both. GitHub builds all packages for a tag.
2. Download the packages of the tag and test those files: Windows against the last release in all levels, Linux up to the title screen, x86 and ARM.
3. `gh release create`, download again, compare the checksums. The owner decides about every release.
