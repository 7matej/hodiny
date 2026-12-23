#include <windows.h>

/*chybí v hlavičkovém souboru*/
extern UINT GetDpiForWindow(HWND hwnd);     

#include "spol.h"
#include "layout.h"

struct layout layout;

void spocitej_layout(float width, float heigh) {
    
    /*dostupné místo pro ciferník*/
    float x = width - 2*ROZMER_OKRAJ;
    float y = heigh - 2*ROZMER_OKRAJ - ROZMER_MEZERA - ROZMER_TEXT_H;

    float d = MIN(x, y);
    layout.R = d/2;

    /*rozmery textu*/
    float text_w = x;
    float text_h = ROZMER_TEXT_H;

    /*rozměry vert. okraje*/
    float okraj_y = (heigh - ROZMER_MEZERA - ROZMER_TEXT_H - d)/2;

    /*souřadnice*/
    layout.cif_center.x = width/2;
    layout.cif_center.y = okraj_y + layout.R;

    layout.text.x = ROZMER_OKRAJ;
    layout.text.w = text_w;
    layout.text.y = okraj_y + d + ROZMER_MEZERA;
    layout.text.h = text_h;
}

int prepocti_pro_dpi(int x, HWND hwnd) {
    return MulDiv(x, GetDpiForWindow(hwnd), USER_DEFAULT_SCREEN_DPI);
}