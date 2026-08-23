#include <windows.h>
#include <stdio.h>

#include "spol.h"
#include "grafika.h"
#include "rozmery.h"

struct rozmery puvodni = {
    .okraj = 50,
    .mezera = 50,
    .text_h = 50,
    
    .font_h = 36,
    
    .min_w = 300,
    .min_h = 500,

    .sek = 2,
    .min = 3,
    .hod = 5,

    .RR = 4,
    .rr = 2,
};
struct rozmery rozmery;


/*chybí v hlavičkovém souboru*/
extern UINT GetDpiForWindow(HWND hwnd);     
extern BOOL AdjustWindowRectExForDpi(LPRECT lpRect, DWORD dwStyle, BOOL bMenu, DWORD dwExStyle, UINT dpi);


static void prepocti(int dpi) {
    short* dst = (short*) &rozmery;
    const short* src = (short*) &puvodni;

    int delka = sizeof(struct rozmery) / sizeof(short);

    for (int i = 0; i < delka; i++) {
        dst[i] = ((int)src[i] * dpi) / USER_DEFAULT_SCREEN_DPI;
        
        if (!dst[i]) {
            dst[i] = 1;
        }
    }
}

void zmen_dpi(HWND hwnd, RECT* nove_okno, int dpi) {
    prepocti(dpi);
    SetWindowPos(
        hwnd, NULL, 
        nove_okno->left, nove_okno->top, 
        nove_okno->right - nove_okno->left,
        nove_okno->bottom - nove_okno->top,
        SWP_NOZORDER | SWP_NOACTIVATE
    );
    ukonci_kresleni();
    zacni_kreslit();
}

void rozmery_init(HWND hwnd) {
    int dpi = GetDpiForWindow(hwnd);
    prepocti(dpi);
}

void uprav_rozmery_okna(HWND hwnd) {
    RECT rct = {0, 0, puvodni.min_w, puvodni.min_h};
    AdjustWindowRectExForDpi(&rct, WS_OVERLAPPEDWINDOW, FALSE, 0, GetDpiForWindow(hwnd));
    SetWindowPos(hwnd, NULL, 
    0, 0,
    rct.right - rct.left,
    rct.bottom - rct.top,
    SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOMOVE
    );
}