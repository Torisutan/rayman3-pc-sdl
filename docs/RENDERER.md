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
(bits per pixel of a window, stencil), `vGetCaps` tells the rest. Open: when no device can be made, the game goes on and crashes, as retail does; the
own drivers need a message there. The window itself is SDL's (`rm3/Specif/sdl_gameitf.c`); `hWindow` is still the one of Windows.

## To watch
- Textures with a palette: only the water circles and the heat haze have them, and no level of the game holds the textures that start these
  effects (`watereffect`, `_heatfx`; searched in all of `Gamedatabin`). The code stays, no session can test it.
- Pixel centres: Direct3D 8 has them at whole numbers, OpenGL at halves; `XYZRHW` coordinates have to move by half a pixel.
- Depth goes from 0 to 1, in OpenGL from -1 to 1; textures drawn into are upside down there.
- `D3DLOCK_DISCARD` and `NOOVERWRITE`: the engine writes on in buffers the card still reads.
- The picture being drawn is read back for shots and pictures of the album. Full screen switches the mode of the monitor; the port will use the
  desktop's.
- Some effects run only in full screen with 32 bits (`PC_DrawList.c`, reflections of light): the driver has to say what it can, not the mode.
