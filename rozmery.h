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

/*obsahuje původní rozměry v pixelech pro monitor s DPI 96 (100%)*/
extern struct rozmery rozmery;
/*obsahuje přepočtené rozměry pro použití v aplikaci*/

extern struct rozmery_cif puvodni_cif;
extern struct rozmery_cif rozmery_cif;
/*rozměry ciferníku jsou ondobně přepočteny při změně velikosti okna na základě poloměru R*/


void zmen_dpi(HWND hwnd, RECT* nove_okno, int dpi);
/*změní velkost okna
*/

void prepocti_rozmery_cif(int R, int R_base);
/*přepočte rozměry prvků ciferníku a uloží je do glob. prěměnné
při změně velikosti okna*/

int prepocti_pro_dpi(int x, HWND hwnd);