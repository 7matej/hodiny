#include <windows.h>
#include <math.h>
#include <time.h>

#include "spol.h"
#include "text.h"
#include "layout.h"
#include "grafika.h"


static HPEN pera[3];
static HBRUSH stetec;

static void vykresli_rucicku(HDC hdc, HPEN pero, int r, int cas);
static void vykresli_tecky(HDC hdc, int rr);
static void spocti_bod(struct bod* vysledek, int r, int cas);


void vykresli(HWND hwnd, struct tm* cas) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hwnd, &ps);
    ERRORREP(!hdc, "Failed to create HDC!");

    spocitej_layout(hwnd);

    /*ciferník*/
    vykresli_tecky(hdc, 2);

    /*ručičky*/
    vykresli_rucicku(hdc, pera[0], layout.R, cas->tm_sec);
    vykresli_rucicku(hdc, pera[1], layout.R*0.9, cas->tm_min);
    vykresli_rucicku(hdc, pera[2], layout.R*0.4, cas->tm_hour * 5 + cas->tm_min/12);

    /*text*/
    char buffer[10];
    strftime(buffer, 9, "%H:%M:%S", cas);
    vykresli_text(hdc, &(layout.text), buffer, vytvor_font());

    EndPaint(hwnd, &ps);
}


static void vykresli_rucicku(HDC hdc, HPEN pero, int r, int cas) {
    struct bod konec;
    spocti_bod(&konec, r, cas);

    HPEN puvodni = SelectObject(hdc, pero);

    MoveToEx(hdc, layout.cif_center.x, layout.cif_center.y, NULL);
    LineTo(hdc, konec.x, konec.y);
    
    SelectObject(hdc, puvodni);
}


static void vykresli_tecky(HDC hdc, int rr) {
    HBRUSH puvodni = SelectObject(hdc, stetec);

    for (int cas = 0; cas < 60; cas += 5) {
        struct bod stred;
        spocti_bod(&stred, layout.R, cas);

        Ellipse(hdc, stred.x-rr, stred.y-rr, stred.x+rr, stred.y+rr);
    }

    SelectObject(hdc, puvodni);
}


static void spocti_bod(struct bod* vysledek, int r, int cas) {
    double uhel = cas * atan(1) * 2 / 15;           /* cas * 2pi / 60*/
    
    vysledek->x = r*sin(uhel) + layout.cif_center.x;
    vysledek->y = -r*cos(uhel) + layout.cif_center.y;
}


static HPEN vytvor_pero(int sirka) {
    HPEN pero = CreatePen(PS_SOLID, sirka, sys_barvy.popredi);
    ERRORREP(!pero, "Failed to create pen!");
    return pero;
}

void zacni_kreslit(void) {
    vypl_barvy();
    /*vytvoření per pro ručičky*/
    pera[0] = vytvor_pero(1);
    pera[1] = vytvor_pero(2);
    pera[2] = vytvor_pero(4);
    /*štětec na tečky*/
    stetec = CreateSolidBrush(sys_barvy.popredi);
    ERRORREP(!stetec, "Failed to create brush!");
}

void ukonci_kresleni(void) {
    for (int i = 0; i < 3; i++) {
        DeleteObject(pera[i]);
    }
    DeleteObject(stetec);
    znic_font();
}