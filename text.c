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