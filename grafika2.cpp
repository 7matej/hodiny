#include <windows.h>
#include <d2d1.h>
#include <dwrite.h>
#include <time.h>

extern "C" {
#include "spol.h"
#include "layout.h"
#include "barvy.h"
}
#include "objekty.h"
#include "grafika2.h"


#define MAKE_POINT2F(structbod) D2D1::Point2F(structbod.x, structbod.y)
#define MAKE_SIZE(structbod) D2D1::SizeF(structbod.x, structbod.y)
#define MAKE_RECT(rect) D2D1::RectF(rect.x, rect.y, rect.x + rect.w, rect.y+rect.h)


struct paleta {
    D2D1_COLOR_F popredi, pozadi;
    ID2D1Brush *stetec_popredi, *stetec_pozadi;
};


static inline void vykresli_cifernik(struct tm* cas, struct paleta* paleta);
static void vykresli_raficku(D2D1_MATRIX_3X2_F* base_trans, struct paleta* paleta, float delka, float tlostka, float cas);
static inline void vypln_paletu(struct paleta* paleta);

extern "C" {

void vykresli(HWND hwnd, struct tm* cas) {
    if FAILED(vytvor_zdr(hwnd)) {return;}

    PAINTSTRUCT ps;
    BeginPaint(hwnd, &ps);
    pRenderTarget->BeginDraw();

    struct paleta paleta;
    vypln_paletu(&paleta);

    pRenderTarget->Clear(&paleta.pozadi);
    vykresli_cifernik(cas, &paleta);


    HRESULT hr = pRenderTarget->EndDraw();
    if (hr == D2DERR_RECREATE_TARGET) {
        uvolni_zdr();
    }
    ERRORREP(FAILED(hr), "Chyba při kreslení");
    EndPaint(hwnd, &ps);
}
}


static void vykresli_cifernik(struct tm* cas, struct paleta* paleta) {
    D2D1::Matrix3x2F base_trans = 
        D2D1::Matrix3x2F::Scale(layout.R, layout.R)*
        D2D1::Matrix3x2F::Translation(MAKE_SIZE(layout.cif_center))
    ;


    /*1. obvod ciferníku*/
    for (int i = 0; i < 60; i++) {
        float r = i % 5 ? ROZMER_R_k : ROZMER_R_K;

        pRenderTarget->SetTransform(
            D2D1::Matrix3x2F::Rotation(i*6)*
            base_trans
        );
        pRenderTarget->FillEllipse(
            D2D1::Ellipse(D2D1::Point2F(0, -1), r, r),
            paleta->stetec_popredi
        );
    }


    /*2. ručičky*/
    if (!cas) {
        return;
    }
    vykresli_raficku(&base_trans, paleta, ROZMER_SEK, ROZMER_T_SEK, cas->tm_sec);
    vykresli_raficku(&base_trans, paleta, ROZMER_MIN, ROZMER_T_MIN, cas->tm_min);
    vykresli_raficku(&base_trans, paleta, ROZMER_HOD, ROZMER_T_HOD, cas->tm_hour * 5 + (float)cas->tm_min/12);


    /*3. středový puntík*/
    pRenderTarget->SetTransform(base_trans);
    pRenderTarget->FillEllipse(D2D1::Ellipse(D2D1::Point2F(), ROZMER_R_T, ROZMER_R_T), paleta->stetec_popredi);
    pRenderTarget->FillEllipse(D2D1::Ellipse(D2D1::Point2F(), ROZMER_R_t, ROZMER_R_t), paleta->stetec_pozadi);

    pRenderTarget->SetTransform(D2D1::Matrix3x2F::Identity());


    /*4. digitální čas*/
    char napis[9];
    wchar_t wnapis[9];
    strftime(napis, 9, "%H:%M:%S", cas);
    
    if (!MultiByteToWideChar(CP_UTF8, 0, napis, 8, wnapis, 9)) {
        return;
    }

    if (!pTextFormat) {
        return;
    }
    pRenderTarget->DrawText(
        wnapis,
        8,
        pTextFormat,
        MAKE_RECT(layout.text),
        paleta->stetec_popredi
    );
}



static void vykresli_raficku(D2D1_MATRIX_3X2_F* base_trans, struct paleta* paleta, float delka, float tlostka, float cas) {
    pRenderTarget->SetTransform(
        D2D1::Matrix3x2F::Rotation(cas*6)*
        *base_trans
    );
    pRenderTarget->DrawLine(
        D2D1::Point2F(0, delka*ROZMER_PRESAH),
        D2D1::Point2F(0, -delka),
        paleta->stetec_popredi,
        tlostka,
        pStrokeStyle
    );
}

static inline void vypln_paletu(struct paleta* paleta) {
    if (tmavy_rezim) {
        paleta->popredi = D2D1::ColorF(D2D1::ColorF::White);
        paleta->pozadi = D2D1::ColorF(D2D1::ColorF::Black);
        paleta->stetec_popredi = pWhiteBrush;
        paleta->stetec_pozadi = pBlackBrush;
    } else {
        paleta->popredi = D2D1::ColorF(D2D1::ColorF::Black);
        paleta->pozadi = D2D1::ColorF(D2D1::ColorF::White);
        paleta->stetec_popredi = pBlackBrush;
        paleta->stetec_pozadi = pWhiteBrush;
    }
}
