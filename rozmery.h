#pragma once

#include <windows.h>

struct rozmery {
    short okraj, mezera, text_h, /*rozložení okna*/
    font_h,                        /*výška fontu*/
    min_w, min_h,               /*minimální rozměry okna*/
    hod, min, sek,              /*tloušťky ručiček*/
    RR, rr;                         /*poloměry teček*/
};

struct rozmery_cif {
    short R,
    hod, min, sek,              /*tloušťky ručiček*/
    Ri, Rv, RR, rr;             /*poloměry teček*/
};

extern struct rozmery puvodni;
/*obsahuje původní rozměry v pixelech pro monitor s DPI 96 (100%)*/
extern struct rozmery rozmery;
/*obsahuje přepočtené rozměry pro použití v aplikaci*/

extern struct rozmery_cif puvodni_cif;
extern struct rozmery_cif rozmery_cif;
/*rozměry ciferníku jsou ondobně přepočteny při změně velikosti okna na základě poloměru R*/


void rozmery_init(HWND hwnd);
/*naplní glob. proměnnou rozměry přepočtenými s ohledem na rozlišení displeje*/

void uprav_rozmery_okna(HWND hwnd);
/*nastaví rozměry nově vytvořeného okna na (min_w, min_h)
pozn.: k získání údajů o DPI je třeba nejprve vytvořit okno*/

void zmen_dpi(HWND hwnd, RECT* nove_okno, int dpi);
/*změní velkost okna, přepočte rozměry
zničí starý font a pera voláním
dpi_zmeneno()
*/

void prepocti_rozmery_cif(int R, int R_base);
/*přepočte rozměry prvků ciferníku a uloží je do glob. prěměnné
při změně velikosti okna*/