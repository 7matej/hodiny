#include <windows.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>

#include "spol.h"
#include "text.h"
#include "layout.h"
#include "rozmery.h"
#include "grafika.h"

#define R_BASE 91


static RECT klient_area = {0};
static HBITMAP buffer = NULL;
static HBITMAP puvodni_buffer = NULL;

static HPEN pera[3];


static bool zmenila_se_velikost(HWND hwnd);
static void vytvor_buffer(HDC hdc);
static HDC start_double_buf(HDC hdc);
static void end_double_buf(HDC hdc, HDC memHDC);

static void vykresli_rucicku(HDC hdc, HPEN pero, int r, int cas);
static void vykresli_tecky(HDC hdc);
static void vykresli_stred(HDC hdc);

static void vykresli_tecku(HDC hdc, struct bod* stred, int rr);
static void spocti_bod(struct bod* vysledek, int r, int cas);

static void obnov_pera(void);
static bool zmenily_se_barvy(void);


void vykresli(HWND hwnd, struct tm* cas) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hwnd, &ps);
    ERRORREP(!hdc, "Failed to create HDC!");

    if (zmenily_se_barvy()) {
        obnov_pera();
    }

    if (zmenila_se_velikost(hwnd)) {
        spocitej_layout(&klient_area);
        prepocti_rozmery_cif(layout.R, R_BASE);

        obnov_pera();
        vytvor_buffer(hdc);
    }
    
    HDC memhdc = start_double_buf(hdc);

    /*ciferník*/
    vykresli_tecky(memhdc);

    /*ručičky*/
    vykresli_rucicku(memhdc, pera[0], layout.R, cas->tm_sec);
    vykresli_rucicku(memhdc, pera[1], layout.R*0.9, cas->tm_min);
    vykresli_rucicku(memhdc, pera[2], layout.R*0.4, cas->tm_hour * 5 + cas->tm_min/12);

    /*středový puntík*/
    vykresli_stred(memhdc);

    /*text*/
    char text_buffer[10];
    strftime(text_buffer, 9, "%H:%M:%S", cas);
    vykresli_text(memhdc, &(layout.text), text_buffer, vytvor_font());

    end_double_buf(hdc, memhdc);
    EndPaint(hwnd, &ps);
}



/*double buffering*/
static bool zmenila_se_velikost(HWND hwnd) {
    RECT rct;
    GetClientRect(hwnd, &rct);

    if (klient_area.right == rct.right && klient_area.bottom == rct.bottom && buffer) {
        return false;
    }
    memcpy(&klient_area, &rct, sizeof(RECT));
    return true;
}

static void vytvor_buffer(HDC hdc) {
    if (buffer) {
        DeleteObject(buffer);
    }
    buffer = CreateCompatibleBitmap(hdc, klient_area.right, klient_area.bottom);
}

static HDC start_double_buf(HDC hdc) {
    HDC memHDC = CreateCompatibleDC(hdc);
    ERRORREP(!memHDC, "Failed to create memory HDC!");
    puvodni_buffer = SelectObject(memHDC, buffer);

    FillRect(memHDC, &klient_area, GetSysColorBrush(COLOR_WINDOW));

    return memHDC;
}

static void end_double_buf(HDC hdc, HDC memHDC) {
    BitBlt(hdc, 0, 0, klient_area.right, klient_area.bottom, memHDC, 0, 0, SRCCOPY);
    SelectObject(memHDC, puvodni_buffer);
    DeleteDC(memHDC);
}



/*vykreslování tvarů*/
static void vykresli_rucicku(HDC hdc, HPEN pero, int r, int cas) {
    struct bod konec;
    spocti_bod(&konec, r, cas);

    HPEN puvodni = SelectObject(hdc, pero);

    MoveToEx(hdc, layout.cif_center.x, layout.cif_center.y, NULL);
    LineTo(hdc, konec.x, konec.y);
    
    SelectObject(hdc, puvodni);
}


static void vykresli_tecky(HDC hdc) {
    HBRUSH puvodni = SelectObject(hdc, GetSysColorBrush(COLOR_WINDOWTEXT));

    int rr;
    for (int cas = 0; cas < 60; cas++) {
        struct bod stred;
        spocti_bod(&stred, layout.R, cas);

        if (!(cas % 5)) {
            rr = rozmery_cif.RR;
        } else {
            rr = rozmery_cif.rr;
        }

        vykresli_tecku(hdc, &stred, rr);
    }

    SelectObject(hdc, puvodni);
}

static void vykresli_stred(HDC hdc) {
    HBRUSH puvodni = SelectObject(hdc, GetSysColorBrush(COLOR_WINDOWTEXT));
        vykresli_tecku(hdc, &(layout.cif_center), rozmery_cif.Rv);
    SelectObject(hdc, GetSysColorBrush(COLOR_WINDOW));
        vykresli_tecku(hdc, &(layout.cif_center), rozmery_cif.Ri);
    SelectObject(hdc, puvodni);
}


static void vykresli_tecku(HDC hdc, struct bod* stred, int rr) {
    Ellipse(hdc, stred->x-rr, stred->y-rr, stred->x+rr, stred->y+rr);
}


static void spocti_bod(struct bod* vysledek, int r, int cas) {
    double uhel = cas * atan(1) * 2 / 15;           /* cas * 2pi / 60*/
    
    vysledek->x = r*sin(uhel) + layout.cif_center.x;
    vysledek->y = -r*cos(uhel) + layout.cif_center.y;
}



/*správa per a dalších objektů*/
static HPEN vytvor_pero(int sirka) {
    HPEN pero = CreatePen(PS_SOLID, sirka, GetSysColor(COLOR_WINDOWTEXT));
    ERRORREP(!pero, "Failed to create pen!");
    return pero;
}

static void vytvor_pera(void) {
    pera[0] = vytvor_pero(rozmery_cif.sek);
    pera[1] = vytvor_pero(rozmery_cif.min);
    pera[2] = vytvor_pero(rozmery_cif.hod);
}

static void znic_pera(void) {
    for (int i = 0; i < 3; i++) {
        if (pera[i]) {
            DeleteObject(pera[i]);
            pera[i] = NULL;
        }
    }
}

static void obnov_pera(void) {
    znic_pera();
    vytvor_pera();
}

void ukonci_kresleni(void) {
    znic_pera();
    znic_font();
    if (buffer) {
        DeleteObject(buffer);
        buffer = NULL;
    }
}

void dpi_zmeneno(void) {
    znic_font();
}

static bool zmenily_se_barvy(void) {
    static COLORREF predchozi_barva = -1;
    COLORREF nova_barva = GetSysColor(COLOR_WINDOWTEXT);

    bool zmena = pera[0] && predchozi_barva != nova_barva;

    predchozi_barva = nova_barva;
    return zmena;
}