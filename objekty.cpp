#include <windows.h>
#include <d2d1.h>

extern "C" {
#include "layout.h"
}
#include "objekty.h"

ID2D1Factory            *pFactory;
ID2D1HwndRenderTarget   *pRenderTarget;
ID2D1SolidColorBrush    *pBlackBrush;
ID2D1SolidColorBrush    *pWhiteBrush;

template <class T> static void SafeRelease(T **ppT) {
    if (*ppT) {
        (*ppT)->Release();
        *ppT = NULL;
    }
}

static void zavolej_layout(void) {
    D2D1_SIZE_F fsize = pRenderTarget->GetSize();
    spocitej_layout(fsize.width, fsize.height);
}


extern "C" {
HRESULT vytvor_nezavisle_zdr(void) {
    return D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &pFactory);
}


HRESULT vytvor_zdr(HWND hwnd) {
    HRESULT hr = S_OK;
    if (pRenderTarget != NULL) {return hr;}
    
    RECT rc;
    GetClientRect(hwnd, &rc);
    D2D1_SIZE_U size = D2D1::SizeU(rc.right, rc.bottom);
    
    hr = pFactory->CreateHwndRenderTarget(
        D2D1::RenderTargetProperties(),
        D2D1::HwndRenderTargetProperties(hwnd, size),
        &pRenderTarget);
    if (FAILED(hr)) {return hr;}


    hr = pRenderTarget->CreateSolidColorBrush(D2D1::ColorF(0, 0, 0), &pBlackBrush);
    if (FAILED(hr)) {return hr;}

    hr = pRenderTarget->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1), &pWhiteBrush);

    zavolej_layout();
    return hr;
}


void resize(HWND hwnd) {
    if (pRenderTarget) {
        RECT rc;
        GetClientRect(hwnd, &rc);

        D2D1_SIZE_U size = D2D1::SizeU(rc.right, rc.bottom);
        pRenderTarget->Resize(size);

        zavolej_layout();
    }
}

void uvolni_zdr(void) {
    SafeRelease(&pBlackBrush);
    SafeRelease(&pWhiteBrush);
    SafeRelease(&pRenderTarget);
}

void uvolni_nezavisle_zdr(void) {
    SafeRelease(&pFactory);
}

}