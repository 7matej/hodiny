#include <windows.h>

/*chybí v hlavičkovém souboru*/
extern UINT GetDpiForWindow(HWND hwnd);     

#include "spol.h"
#include "layout.h"

struct layout layout;

void spocitej_layout(int width, int heigh) {
    
    /*dostupné místo pro ciferník*/
    int x = width - 2*ROZMER_OKRAJ;
    int y = heigh - 2*ROZMER_OKRAJ - ROZMER_MEZERA - ROZMER_TEXT_H;

    int d = MIN(x, y);
    layout.R = d/2;

    /*rozmery textu*/
    int text_w = x;
    int text_h = ROZMER_TEXT_H;

    /*rozměry vert. okraje*/
    int okraj_y = (heigh - ROZMER_MEZERA - ROZMER_TEXT_H - d)/2;

    /*souřadnice*/
    layout.cif_center.x = width/2;
    layout.cif_center.y = okraj_y + layout.R;

    layout.text.left = ROZMER_OKRAJ;
    layout.text.right = ROZMER_OKRAJ + text_w;
    layout.text.top = okraj_y + d + ROZMER_MEZERA;
    layout.text.bottom = layout.text.top + text_h;
}

int prepocti_pro_dpi(int x, HWND hwnd) {
    return MulDiv(x, GetDpiForWindow(hwnd), USER_DEFAULT_SCREEN_DPI);
}