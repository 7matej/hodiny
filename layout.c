#include <windows.h>

/*chybí v hlavičkovém souboru*/
extern UINT GetDpiForWindow(HWND hwnd);     

#include "spol.h"
#include "layout.h"

struct layout layout;

void spocitej_layout(float width, float heigh) {
    
    /*dostupné místo pro ciferník a text*/
    float x = width - 2*ROZMER_OKRAJ;
    float y = heigh - 2*ROZMER_OKRAJ - ROZMER_MEZERA;

    /*výpočet zvětšení ciferníku s*/
    float s1 = x/ROZMER_D;
    float s2 = (y - ROZMER_H * (1 - ROZMER_P))/(ROZMER_D + ROZMER_H * ROZMER_P);
    float s = MIN(s1, s2);

    /*rozměry ciferníku*/
    float d = ROZMER_D * s;
    layout.R = d/2;

    /*rozmery textu*/
    float text_w = x;
    float text_h = ROZMER_H*((s-1)*ROZMER_P + 1);
    layout.font_h = ROZMER_FONT_H*((s-1)*ROZMER_P + 1);

    /*rozměry vert. okraje*/
    float okraj_y = (heigh - ROZMER_MEZERA - text_h - d)/2;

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