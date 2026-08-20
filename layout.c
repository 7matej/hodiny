#include <windows.h>

#include "spol.h"
#include "rozmery.h"
#include "layout.h"

struct layout layout;

void spocitej_layout(RECT* rct) {
    
    /*dostupné místo pro ciferník*/
    int x = rct->right - 2*rozmery.okraj;
    int y = rct->bottom - 2*rozmery.okraj - rozmery.mezera - rozmery.text_h;

    int d = x;
    if (y < x) {
        d = y;
    }

    layout.R = d/2;

    /*rozmery textu*/
    int text_w = x;
    int text_h = rozmery.text_h;

    /*rozměry vert. okraje*/
    int okraj_y = (rct->bottom - rozmery.mezera - rozmery.text_h - d)/2;

    /*souřadnice*/
    layout.cif_center.x = rct->right/2;
    layout.cif_center.y = okraj_y + layout.R;

    layout.text.left = rozmery.okraj;
    layout.text.right = rozmery.okraj + text_w;
    layout.text.top = okraj_y + d + rozmery.mezera;
    layout.text.bottom = layout.text.top + text_h;
}