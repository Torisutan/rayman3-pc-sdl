rayman3-pc-sdl {version}, Windows ({bits} bits)
https://github.com/Torisutan/rayman3-pc-sdl

Rayman 3: Hoodlum Havoc (PC, 2003) with a current engine, built from the decompiled source: SDL3 in place
of DirectX, renderers for Vulkan 1.3 and OpenGL 3.3, no protection, no setup program. No game data is included:
you need your own copy of the game (GOG release).

Install
1. Unpack the zip into a folder of its own.
2. Start Rayman3.exe. The first time it asks for the folder of the installed game (the one that holds
   Gamedatabin) and remembers it. That folder is only read.
Or copy Rayman3.exe into the game's folder; keep the original Rayman3.exe under another name first.
Needs Windows 10 (1903) or later. Nothing else has to be installed.

Renderers: Vulkan is the default; where it cannot begin, OpenGL takes its place. Alt+F11 changes it in the
game. Renderer=Vulkan or Renderer=OpenGL3 under [Rayman3] in Ubi.ini chooses the one to start with.

Settings, saved games and pictures: Documents\UbiSoft\Rayman 3. What is there from the original game is
copied once; the old files stay. An empty file named portable.txt in the game's folder keeps them there.

Gamepad (layout of the original Xbox release): A jump, X fist, B life bar and grimace, Y look, LT roll,
RT lock on, right stick camera, Start menu. In the menu A enters, B goes back.

Most of this has been tested by programs, little of it by hand. Please report problems on GitHub, with the
level and what you did.

Photos in JPEG format go through libjpeg-turbo: this software is based in part on the work of the Independent
JPEG Group. The videos are read with FFmpeg (LGPL 2.1 or later), whose source and build are in ports/ffmpeg of
the repository. The licences of the libraries are in the folder licenses.

Rayman is a trademark of Ubisoft. This project is not affiliated with or endorsed by Ubisoft.
