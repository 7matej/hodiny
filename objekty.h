#pragma once
#include <windows.h>

#ifdef __cplusplus
#include <d2d1.h>
#include <dwrite.h>

extern ID2D1Factory            *pFactory;
extern ID2D1HwndRenderTarget   *pRenderTarget;
extern ID2D1SolidColorBrush    *pBlackBrush;
extern ID2D1SolidColorBrush    *pWhiteBrush;
extern ID2D1StrokeStyle        *pStrokeStyle;
extern IDWriteFactory          *pDWriteFactory;
extern IDWriteTextFormat       *pTextFormat;

extern "C" {
#endif

HRESULT vytvor_nezavisle_zdr(void);
HRESULT vytvor_zdr(HWND hwnd);
void resize(HWND hwnd);
void uvolni_zdr(void);
void uvolni_nezavisle_zdr(void);


#ifdef __cplusplus
}
#endif