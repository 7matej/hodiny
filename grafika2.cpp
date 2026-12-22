#include <windows.h>
#include <d2d1.h>
#include <time.h>
#include <assert.h>

extern "C" {
#include "spol.h"
#include "layout.h"
}
#include "objekty.h"
#include "grafika2.h"


#define MAKE_POINT2F(structbod) D2D1::Point2F(structbod.x, structbod.y)
#define MAKE_SIZE(structbod) D2D1::SizeF(structbod.x, structbod.y)


static void vykresli_cifernik(void);



extern "C" {

void vykresli(HWND hwnd, struct tm* cas) {
    if FAILED(vytvor_zdr(hwnd)) {return;}

    PAINTSTRUCT ps;
    BeginPaint(hwnd, &ps);
    pRenderTarget->BeginDraw();


    pRenderTarget->Clear(D2D1::ColorF(D2D1::ColorF::White));
    vykresli_cifernik();


    HRESULT hr = pRenderTarget->EndDraw();
    if (hr == D2DERR_RECREATE_TARGET) {
        uvolni_zdr();
    }
    ERRORREP(FAILED(hr), "Chyba při kreslení");
    EndPaint(hwnd, &ps);
}
}


static void vykresli_cifernik(void) {
    D2D1::Matrix3x2F base_trans = 
        D2D1::Matrix3x2F::Scale(layout.R, layout.R)*
        D2D1::Matrix3x2F::Translation(MAKE_SIZE(layout.cif_center))
    ;
    
    for (int i = 0; i < 60; i++) {
        pRenderTarget->SetTransform(
            D2D1::Matrix3x2F::Rotation(i*6)*
            base_trans
        );
        pRenderTarget->FillEllipse(
            D2D1::Ellipse(D2D1::Point2F(0, -1), 0.03, 0.03),
            pBlackBrush
        );
    }

    pRenderTarget->SetTransform(D2D1::Matrix3x2F::Identity());
}