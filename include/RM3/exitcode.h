#ifndef __RM3_EXITCODE_H__
#define __RM3_EXITCODE_H__

/* what a program that starts the game gets when it cannot run; recomplauncher.json has a text for each. The numbers are those of rayman2-pc-sdl */
enum GAM_tdeExitCode_
{
    GAM_E_ExitNoGameFolder = 10,
    GAM_E_ExitSecondGame   = 11,
    GAM_E_ExitNoWindow     = 14,
    GAM_E_ExitNoDevice     = 15,
    GAM_E_ExitNoFile       = 18         /* a file of the game cannot be opened, and the player does not try again */
};

#endif
