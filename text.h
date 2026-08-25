#pragma once

#include <windows.h>

#define FONT_SIZE 12

//struct barvy {
//    COLORREF popredi, pozadi;
//};

extern struct barvy sys_barvy;

HFONT vytvor_font(void);
/*vytvoří font / vrátí uložený font*/

void znic_font(void);
/*zničí uložený font*/

//void vypl_barvy(void);
/*vyplní globální proměnnou sys_barvy*/


void vykresli_text(HDC hdc, RECT* cil, char* text, HFONT font);
/*vykreslí daný text do obdélníku vycentrovaně*/