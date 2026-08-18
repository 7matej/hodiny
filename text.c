#include <windows.h>

#include "spol.h"
#include "text.h"

static HFONT hf = NULL;
struct barvy sys_barvy;

HFONT vytvor_font(void) {
    if (hf) {
        return hf;
    }
    
    HDC hdc = GetDC(NULL);
    int lfHeight = -MulDiv(FONT_SIZE, GetDeviceCaps(hdc, LOGPIXELSY), 72);
    ReleaseDC(NULL, hdc);

    hf = CreateFont(lfHeight, 0, 0, 0, 0, FALSE, 0, 0, 0, 0, 0, 0, 0, "Century Gothic");

    if (hf) {
        return hf;
    }

    /*náhradní font*/
    hf = GetStockObject(DEFAULT_GUI_FONT);
    return hf;

}

void znic_font(void) {
    DeleteObject(hf);
}

void vypl_barvy(void) {
    sys_barvy.pozadi = GetSysColor(COLOR_WINDOW);
    sys_barvy.popredi = GetSysColor(COLOR_WINDOWTEXT);
}



void vykresli_text(HDC hdc, RECT* cil, char* text, HFONT font) {
    SetBkColor(hdc, sys_barvy.pozadi);
    SetTextColor(hdc, sys_barvy.popredi);

    HFONT stary = SelectObject(hdc, font);
    DrawText(hdc, text, -1, cil, DT_CENTER | DT_SINGLELINE | DT_VCENTER);
    SelectObject(hdc, stary);
}