#ifndef __GAM_GAMEMENU2D_SCREENMENU2D_H__
#define __GAM_GAMEMENU2D_SCREENMENU2D_H__

struct M2D_tdstScreenSize_
{
    int lWidth;
    int lHeight;
};

void M2D_fn_vStoreScreenOptions(void);      /* when the page opens: what is in use */
void M2D_fn_vChangeScreenOption(int lDirection);        /* the chosen line, 1: to the right, -1: to the left */
void M2D_fn_vApplyScreenOptions(void);

#endif
