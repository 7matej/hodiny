#include <windows.h>
#include <math.h>

#include "spol.h"
#include "grafika.h"

struct bod {
    int x,y;
};

HPEN pera[3];

static void vykresli_rucicku(HDC hdc, HPEN pero, int r, int cas);
static void spocti_bod(struct bod* vysledek, int r, int cas);


void vykresli(HWND hwnd, struct tm* cas) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hwnd, &ps);
    ERRORREP(!hdc, "Failed to create HDC!");

    vykresli_rucicku(hdc, pera[0], R, cas->tm_sec);
    vykresli_rucicku(hdc, pera[1], R*0.9, cas->tm_min);
    vykresli_rucicku(hdc, pera[2], R*0.4, cas->tm_hour * 5);


    EndPaint(hwnd, &ps);
}


static void vykresli_rucicku(HDC hdc, HPEN pero, int r, int cas) {
    struct bod konec;
    spocti_bod(&konec, r, cas);

    HPEN puvodni = SelectObject(hdc, pero);

    MoveToEx(hdc, CIF_CENTER_X, CIF_CENTER_Y, NULL);
    LineTo(hdc, konec.x, konec.y);
    
    SelectObject(hdc, puvodni);
}


static void spocti_bod(struct bod* vysledek, int r, int cas) {
    double uhel = cas * atan(1) * 2 / 15;           /* cas * 2pi / 60*/
    
    vysledek->x = r*sin(uhel) + CIF_CENTER_X;
    vysledek->y = -r*cos(uhel) + CIF_CENTER_Y;
}


static HPEN vytvor_pero(int sirka, COLORREF barva) {
    HPEN pero = CreatePen(PS_SOLID, sirka, barva);
    ERRORREP(!pero, "Failed to create pen!");
    return pero;
}

void zacni_kreslit(void) {
    /*vytvoření per pro ručičky*/
    COLORREF barva = GetSysColor(COLOR_WINDOWTEXT);
    pera[0] = vytvor_pero(1, barva);
    pera[1] = vytvor_pero(2, barva);
    pera[2] = vytvor_pero(4, barva);
}

void ukonci_kresleni(void) {
    for (int i = 0; i < 3; i++) {
        DeleteObject(pera[i]);
    }
}

