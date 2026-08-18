#include <windows.h>
#include <math.h>

#include "spol.h"
#include "grafika.h"


struct bod {
    int x,y;
};
static void vykresli_rucicku(HDC hdc, int r, int cas);
static void spocti_bod(struct bod* vysledek, int r, int cas);


void vykresli(HWND hwnd, struct tm* cas) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hwnd, &ps);
    ERRORRET(!hdc, "Failed to create HDC!");

    vykresli_rucicku(hdc, CIF_W/2, cas->tm_sec);

    EndPaint(hwnd, &ps);
}


static void vykresli_rucicku(HDC hdc, int r, int cas) {
    struct bod konec;
    spocti_bod(&konec, r, cas);

    MoveToEx(hdc, CIF_CENTER_X, CIF_CENTER_Y, NULL);
    LineTo(hdc, konec.x, konec.y);
    //ERRORRET(1, "vykresluje_se");
}


static void spocti_bod(struct bod* vysledek, int r, int cas) {
    double uhel = cas * atan(1) * 2 / 15;           /* cas * 2pi / 60*/
    
    vysledek->x = r*sin(uhel) + CIF_CENTER_X;
    vysledek->y = -r*cos(uhel) + CIF_CENTER_Y;
}