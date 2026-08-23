#pragma once

#include <windows.h>

struct rozmery {
    short okraj, mezera, text_h, /*rozložení okna*/
    font_h,                        /*výška fontu*/
    min_w, min_h,               /*minimální rozměry okna*/
    hod, min, sek,              /*tloušťky ručiček*/
    RR, rr;                         /*poloměry teček*/
};

extern struct rozmery puvodni;
/*obsahuje původní rozměry v pixelech pro monitor s DPI 96 (100%)*/

extern struct rozmery rozmery;
/*obsahuje přepočtené rozměry pro použití v aplikaci*/


void rozmery_init(HWND hwnd);
/*naplní glob. proměnnou rozměry přepočtenými s ohledem na rozlišení displeje*/

void uprav_rozmery_okna(HWND hwnd);
/*nastaví rozměry nově vytvořeného okna na (min_w, min_h)
pozn.: k získání údajů o DPI je třeba nejprve vytvořit okno*/

void zmen_dpi(HWND hwnd, RECT* nove_okno, int dpi);
/*změní velkost okna, přepočte rozměry
zničí starý font a pera voláním
ukonci_kresleni();
zacni_kreslit();
*/