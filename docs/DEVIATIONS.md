# Departures from the original

What the port does differently on purpose, apart from fixed errors ([BUGS.md](BUGS.md)). On a 4:3 screen the picture is that of the original.

| # | What | The original | Here | Where |
|---|------|--------------|------|-------|
| 1 | Menus, texts, displays and loading pictures on a screen wider than 4:3 | stretched to the whole width or out of place | keep their shape, in a 4:3 area in the middle; black beside menus and loading pictures. Fades and effects over the whole width still cover the screen | `GLI/Area2D.h` |
| 2 | Videos on a screen wider than 4:3 | as wide as the screen, cut off above and below | as high as the screen | `VID_Specif.c` |
| 3 | What counts as outside the picture on a screen wider than 4:3 | the angle of view is widened in proportion, which is wrong from about 32:9 | calculated from the tangent | `GLI_xAdjustCameraToViewport2` in `GLI/Camera.c` |
| 4 | `Gli_Mode` in `Ubi.ini` | numbers only, from the setup program | also `Desktop`: full screen in the size of the desktop; 4:3 on a monitor narrower than that, where the original's menus are out of place. `Desktop` is the default for a player without settings | `GLI_vParseDisplayMode` in `PC_Device.c` |
| 5 | `toudi_00`, the level in 2D, on a screen wider than 4:3 | shows where its scenery ends | black sides | `fn_vDisplayFix` in `GAM/specif/PC/DspFix.c` |
| 6 | Options, `Video` | the consoles had this page, the PC had a setup program | full screen, size and renderer; Enter takes them at once and keeps them in `Ubi.ini`, Back leaves everything as it was | `GAM/GameMenu2D/ScreenMenu2D.c`, `GAM_fn_vAskForScreen` in `sdl_gameitf.c` |
| 7 | A photo for the album on a screen wider than 4:3 | the whole width, with black above and below in the album's 4:3 frame | the middle of the picture, which fills the frame | `GLI_bGetReducedBackBuffer` in `GLI/Specif/PC_Device.c` |
| 8 | Score and the player's life bar on a screen wider than 4:3 | as 1 | at the left and right edge of the screen, as far from it as in 4:3. The life bar of a boss, which is as wide as a 4:3 picture, stays in the middle | `GLI_fn_fGetPercentBeside2DArea` in `GLI/Area2D.h`, `AGO3.cpp`, `PC_DrawObj.c` |

The view of the levels needed no change: the original already shows more at the sides on a wider screen.
