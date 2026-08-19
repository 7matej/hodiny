#include <windows.h>

#include "spol.h"
#include "layout.h"

struct layout layout;

void spocitej_layout(RECT* rct) {
    
    /*dostupné místo pro ciferník*/
    int x = rct->right - 2*OKRAJ;
    int y = rct->bottom - 2*OKRAJ - MEZERA - TEXT_H;

    int d = x;
    if (y < x) {
        d = y;
    }

    layout.R = d/2;

    /*rozmery textu*/
    int text_w = x;
    int text_h = TEXT_H;

    /*rozměry vert. okraje*/
    int okraj_y = (rct->bottom - MEZERA - TEXT_H - d)/2;

    /*souřadnice*/
    layout.cif_center.x = rct->right/2;
    layout.cif_center.y = okraj_y + layout.R;

    layout.text.left = OKRAJ;
    layout.text.right = OKRAJ + text_w;
    layout.text.top = okraj_y + d + MEZERA;
    layout.text.bottom = layout.text.top + text_h;
}