#include <windows.h>

#include "spol.h"
#include "rozmery.h"
#include "text.h"

static HFONT hf = NULL;
//struct barvy sys_barvy;

HFONT vytvor_font(void) {
    if (hf) {
        return hf;
    }
    

    hf = CreateFont(
        -rozmery.font_h, 0,     /*rozměry*/
        0, 0,                   /*otočení*/
        FW_LIGHT,               /*tloušťka*/
        0,                      /*kurzíva*/
        0, 0,                   /*podtržení, přeškrtnutí*/
        ANSI_CHARSET,           /*charset*/
        OUT_TT_PRECIS,          /*pokud je v systému více fontů se stejným názvem, použije se TrueType font*/
        0,                      /*ořezání textu*/
        CLEARTYPE_QUALITY,      /*kvalita vykreslení fontu*/
        VARIABLE_PITCH | FF_ROMAN,  /*řídí výběr fontu, pokud není vyžádaný font dostupný*/
        "Sitka Display");

    if (hf) {
        return hf;
    }

    /*náhradní font*/
    hf = GetStockObject(DEFAULT_GUI_FONT);
    return hf;

}

void znic_font(void) {
    if (hf) {
        DeleteObject(hf);
    }
    hf = NULL;
}

//void vypl_barvy(void) {
//    sys_barvy.pozadi = GetSysColor(COLOR_WINDOW);
//    sys_barvy.popredi = GetSysColor(COLOR_WINDOWTEXT);
//}



void vykresli_text(HDC hdc, RECT* cil, char* text, HFONT font) {
    SetBkColor(hdc, GetSysColor(COLOR_WINDOW));
    SetTextColor(hdc, GetSysColor(COLOR_WINDOWTEXT));

    HFONT stary = SelectObject(hdc, font);
    DrawText(hdc, text, -1, cil, DT_CENTER | DT_SINGLELINE | DT_VCENTER);
    SelectObject(hdc, stary);
}