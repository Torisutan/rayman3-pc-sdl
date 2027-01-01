# Renderer (Phase 3)

What the engine asks of Direct3D 8 today, and how the own drivers take its place. Counted on 2026-12-31, commit `e6036fd`.

## What there is
About 45 different methods at some 550 places in 17 files of `GLI/Specif` (`src/`), all through `GLI_g_p_stD3DDevice` or the object itself.

| File | What it needs |
|---|---|
| `PC_Device.c`, `PC_DeviceCaps.c`, `PC_DisplayMode.c` | device, back buffer, display modes, formats, `Present`, clearing, screen shots (front buffer; back buffer made smaller) |
| `PC_DrawObj.c`, `PC_DrawBuf.c`, `PC_DrawAGO2.c`, `PC_DrawList.c` | the objects: dynamic and fixed vertex and index buffers, world matrices, lights, sorted lists |
| `PC_DrawMat.c`, `PC_DeviceState.h` | materials: texture stages, blending, texture matrices; a copy of the states saves calls that change nothing |
| `PC_Quads.c`, `PC_Particle.c`, `PC_GrassFx.cpp` | quads of the screen and in the world, particles, grass |
| `PC_WaterFx.cpp`, `PC_WaterEffect.c`, `PC_HeatFx.c` | moving water (two streams), textures the processor writes (with a palette) |
| `PC_Stencil.c`, `PC_ShadowVol.c` | stencil: shadow volumes, reflections |
| `PC_Surface.c`, `PC_Texture.c` | textures with their smaller levels, rendering into a texture, the texture of the videos |

**Vertices.** Everything is fixed function: both "vertex shaders" of retail are declarations without a program (where position, normal and colour
are). Position with normal, colour and up to four texture coordinates; ready screen coordinates (`XYZRHW`) for 2D; colours in a stream of their
own. Triangle lists, strips and one fan, indices of 16 bits.

**Texture stages.** `MODULATE`, `MODULATE2X`, `SELECTARG1`, `SELECTARG2`, `ADD`, `BLENDCURRENTALPHA`, `DISABLE`; arguments texture, diffuse, current;
coordinates from the vertex or from the normal in camera space, with a matrix. Formats: 8888, 565, 1555, 4444, DXT1, DXT3, 8 bits with a palette.

**The rest.** Alpha test (`>=`), blending, depth, stencil, culling, writing single colours, fog per vertex (linear), the lights of Direct3D.

## How it changes
1. **A table of entry points**, `GLI_DRV_` (`GLI/Specif/GLI_Drivers.c`), as in rayman2-pc-sdl. The engine sees no `IDirect3D` and no `D3D` name any more:
   own handles for buffers and textures, own enums for states. The first driver behind the table is Direct3D 8 itself and passes every call on.
   So each step still has the same calls as retail, and the sessions prove it.
2. **`GliGL3vf.dll/`**, OpenGL 3.3 core: a shader that does what the fixed function did, driven by the states. Compared as pictures.
3. **`GliVKvf.dll/`**, Vulkan 1.3; what both use moves to `GliShared/`.
4. The Direct3D driver leaves the game and stays under `tests/`: the comparison with retail by calls goes on working for everything above the table.

The order within step 1: states and stages, matrices and lights, textures and surfaces, buffers and draws, last the device and the window. After each,
the sessions must show the same calls.

Done, all of step 1: outside `PC_DriverD3D8.c` nothing knows Direct3D any more. A vertex format is Direct3D's number; one that takes colours or
texture coordinates from the second stream is made by the driver (`ulCreateVertexFormat`). `bCreateDevice` gets the wish and answers with what there is
(bits per pixel of a window, stencil), `vGetCaps` tells the rest. When no device can be made, a message says it (bug 114). The window itself is SDL's (`rm3/Specif/sdl_gameitf.c`); `hWindow` is still the one of Windows.

Step 2, state of 2026-12-31: the driver is there and draws everything the sessions show. `Renderer=OpenGL3` under `[Rayman3]` in `Ubi.ini` chooses it,
before the window is made (`GLI_fn_vSelectDriver`). Without the line it is Vulkan, where that cannot begin OpenGL (2027-01-01); Direct3D 8 is an option of the build.
- `gl_dev.c` context, own picture, showing it; `gl_draw.c` brings the states to OpenGL and draws; `gl_buf.c`, `gl_tex.c`.
- `GliShared/` holds what the Vulkan driver uses as well: the states as the engine set them, matrices, lights and the data for the shaders
  (`src/shr_states.c`, `GLI_FixedFunction.h`), and the shaders themselves (`shaders/`), compiled into the program.
- The data of the shaders are blocks for Vulkan and single uniforms for OpenGL, of which only the changed ones are sent. As a block for each draw a
  picture of the level took 8.6 to 12 ms on this PC (Intel UHD Graphics) in four ways of sending it, with single uniforms 5.2 to 6.
- Everything is drawn into a picture of its own whose first line is the top one, as in Direct3D, so what is drawn into a texture is the right way up. It is
  turned over and fitted into the window when it is shown.
- Threads: none but those of the sound exist, loading screens are drawn by the game's own. The context stays with it.
- Compared under Wine, both drivers in the software renderer of Mesa, every 20th picture by all pixels, `TexturesCompressed=0`: `moves` (900 pictures),
  `swamp_60` and `knaar_10` (1000 each): mean difference below 0.005 of 255. One picture is off, the logo behind the video, stretched from 640 to 800:
  D3DX places the points of its linear filter in another way (open; 2.4 % of the pixels by more than 8).
- The driver says that it cannot do DXT: the textures are then used as they are in the file and have none of the blocks of the compression.
  With `TexturesCompressed=1` (what the settings program writes) retail's picture is the worse one.
- The harness counts and shoots the pictures of OpenGL too (`SwapBuffers`, `tools/ref/run.c`). There are no calls to compare.
- Full screen (640 x 480 on a monitor of that size), another window in front at picture 700, the device made anew: 90 pictures as with Direct3D, the
  logo too, since nothing is stretched there. `tower_20` as the other levels.
- On a real graphics card (Intel UHD Graphics, Windows, hidden window, `R3_RENDERER=OpenGL3` with `tools/ref/run.py`): `moves` runs, 4.6 ms a picture in the level,
  with Direct3D 7.1 ms; again while the PC was busy: 10.0 and 14.7 ms (no waiting for the monitor).
- A driver must not decide how the game counts: Direct3D 8 sets the x87 to 24 bits, so the engine now does it itself (PLAN.md, "Arithmetic").
  With it the 19 pictures of `moves` up to 1900 differ from Direct3D's only by the compression of the textures (less than 1 % of the pixels by more
  than 8 in the level).
- Without a device another renderer takes its place (step 4); when none can begin a message comes and the program ends (bug 114).
- Album (four pictures put into `SnapShot`, pages turned both ways): mean difference at most 0.05 of 255. The pictures the game takes for it (512 x 512,
  `GLI_vAskToTakePicture`, called by a test build): 1 % of the pixels by more than 8, another filter makes them smaller.
- The snapshot of the whole screen has no key in the data of the game (its entry has no key words): nobody can use it. Called by a test build it is right with
  OpenGL; Direct3D copies it from the desktop in a window, black where the window is hidden.
- Not tested: a real monitor.

Step 3, state of 2026-12-31: the Vulkan 1.3 driver draws everything the sessions show. `Renderer=Vulkan` chooses it. Building it needs the Vulkan SDK
(headers and `glslc`); without it the program is built without this renderer. SDL loads Vulkan, nothing is linked.
- `vk_dev.c` card, window, showing the picture; `vk_mem.c` memory, submissions, what is released while the card still needs it; `vk_draw.c` states and
  drawing; `vk_buf.c`, `vk_tex.c`. Only core 1.3: dynamic rendering, most states set as they come, so a pipeline is needed only for each vertex format
  with each kind of blending.
- Two submissions are under way at most. Copies into buffers and textures go before all that is drawn, unless something already drawn needs the old
  contents. A buffer that is written anew gets another part of memory while the card reads the old one.
- Buffers the game reads again (the level's own objects) are sent before the next draw from them, not when they are unlocked: loading a level,
  `GLI_lAddElementToObjectVertexBuffers` locks the whole buffer, up to megabytes, for every object it adds. Sent each time that was gigabytes in one
  submission, and `commando`, `flash_10` and `intro_10` ended for want of memory. OpenGL does the same, to load faster.
- Compared as OpenGL was: `moves` (900 pictures), `swamp_60`, `knaar_10`, `tower_20` (1000 each) and full screen with another window in front at
  picture 400: as Direct3D, but for the logo named above. The software renderer is Mesa's (lavapipe, 32 bits).
- The validation layer of Khronos, with the checks of synchronization, says nothing over 800 pictures of `moves` (it does when a barrier is taken out).
  It exists in 64 bits only: a Wine without its 32-bit half passes the calls of the game on to it.
- On real cards the pictures are those of OpenGL (at most 0.7 % of the pixels by more than 8). Milliseconds a picture in the level on the same card,
  Intel UHD Graphics, no waiting for the monitor: Vulkan 2.1, OpenGL 5.5. On the NVIDIA GeForce MX130, which the driver takes by itself: 1.9.
  Windows gives OpenGL and Direct3D the Intel card on this PC.
- Album as with OpenGL: mean difference at most 0.05 of 255.
- Not tested: a real monitor, a window whose size changes.

Step 4, state of 2026-12-31: changing the renderer while the game runs. Alt+F11 takes the next one of the list and writes it to `Ubi.ini`.
- It goes the way the game has for full screen when another window was in front: pause, release everything, make it anew, go on
  (`GAM_fn_iRestoreApplication`). In between the window is replaced, since one is made for one kind of renderer.
- A renderer that cannot begin gives way to the one before it (`GAM_fn_bTakeOtherDriver`); `Ubi.ini` keeps that one.
- The same at the start: the next of the list is tried, `Ubi.ini` stays as it is. Tried: Vulkan without its library, without a driver; OpenGL older than
  3.3; Direct3D with a full screen mode the monitor does not have; all of them at once (the message).
- Compared with a run that stays on Direct3D 8, every 20th picture: Direct3D, OpenGL, Vulkan, Direct3D in a level, in a window and in full screen, and
  with Vulkan missing: all equal. With the album open: equal but for the filter of the photos (0.04 of 255). During the video: some pictures later.
- Direct3D counts what was not released when its device goes (a warning in the log): nothing.
- That way had two bugs of retail (115, 116).

Proof, 2026-12-31: all 61 levels, 1000 pictures each with Direct3D 8, OpenGL and Vulkan (software renderers), every 20th from picture 700 on compared.
All ran to the end. Counted are pixels that differ by more than 8 of 255, in the worst picture of a level:
- 55 levels: at most 0.11 %, 46 of them at most 0.02 %.
- `sk8_00`, `sk8_10`, `sk8_20` (up to 58 %, pulsing light) and `staff` (3.3 %, dance and spotlights): two runs with Direct3D differ from each other just
  as much (20, 39, 56 and 3.4 %).
- `wood_50` (0.4 %, one picture): Globox's mouth while he speaks. Not repeated with Direct3D; `moor_19` showed the same.
- `knaar_70` (1.7 %, sparks and flames of the torches): repeated, the three are alike. It strays by itself: of three Direct3D runs with the clock 0.1 ms
  earlier (`R3_CLOCK=-100`) one differs from the other two by 1.6 %. What strays is not known; not the start value of `rand`, which was the same.
- Milliseconds a picture in the level (`moves`, 1100 pictures, one figure for each run), no waiting for the
  monitor. Intel UHD Graphics: Direct3D 8 8.1 and 7.1, OpenGL 4.7 and 5.0, Vulkan 1.6. NVIDIA GeForce MX130: Vulkan 2.2 and 2.0.

Since 2027-01-01 Vulkan is the default; OpenGL takes its place where it cannot begin, then Direct3D 8 (tried with Vulkan's drivers switched off:
`VK_LOADER_DRIVERS_DISABLE=*`). The test tools ask for Direct3D 8 (`tools/ref/run.py`), `R3_RENDERER=default` leaves the choice to the port.

## To watch
- Textures with a palette: only the water circles and the heat haze have them, and no level of the game holds the textures that start these
  effects (`watereffect`, `_heatfx`; searched in all of `Gamedatabin`). The code stays, no session can test it.
- Pixel centres: Direct3D 8 has them at whole numbers, OpenGL at halves; `XYZRHW` coordinates have to move by half a pixel.
- Depth goes from 0 to 1, in OpenGL from -1 to 1; textures drawn into are upside down there.
- `D3DLOCK_DISCARD` and `NOOVERWRITE`: the engine writes on in buffers the card still reads.
- The picture being drawn is read back for shots and pictures of the album. Full screen switches the mode of the monitor; the port will use the
  desktop's.
- Some effects run only in full screen with 32 bits (`PC_DrawList.c`, reflections of light): the driver has to say what it can, not the mode.
