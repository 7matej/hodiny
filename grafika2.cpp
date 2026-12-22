#include <windows.h>
#include <d2d1.h>
#include <time.h>
#include <assert.h>

extern "C" {
#include "layout.h"
}
#include "objekty.h"
#include "grafika2.h"

extern "C" {

void vykresli(HWND hwnd, struct tm* cas) {
    if FAILED(vytvor_zdr(hwnd)) {return;}

    PAINTSTRUCT ps;
    BeginPaint(hwnd, &ps);
    pRenderTarget->BeginDraw();

    pRenderTarget->Clear(D2D1::ColorF(D2D1::ColorF::White));
    assert(layout.R != 0);

    HRESULT hr = pRenderTarget->EndDraw();
    if (hr == D2DERR_RECREATE_TARGET) {
        uvolni_zdr();
    }
    EndPaint(hwnd, &ps);
}
}