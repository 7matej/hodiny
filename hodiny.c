#include <windows.h>
#include <time.h>

#include "grafika2.h"
#include "objekty.h"
#include "layout.h"
#include "barvy.h"
#include "spol.h"

static const char jmeno_tridy[] = "HodinyHlOkno";

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
    LPSTR lpCmdLine, int nCmdShow)
{

    //Step 1: Registering the Window Class
    WNDCLASSEX wc;
    wc.cbSize        = sizeof(WNDCLASSEX);
    wc.style         = CS_VREDRAW | CS_HREDRAW;
    wc.lpfnWndProc   = WndProc;
    wc.cbClsExtra    = 0;
    wc.cbWndExtra    = 0;
    wc.hInstance     = hInstance;
    wc.hIcon         = NULL;
    wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = GetStockObject(HOLLOW_BRUSH);
    wc.lpszMenuName  = NULL;
    wc.lpszClassName = jmeno_tridy;
    wc.hIconSm       = NULL;

    ERRORREP(!RegisterClassEx(&wc), "Window Registration Failed!");

    /*doporučeno z bezpečnostních důvodů před vytvořením Timeru*/
    BOOL zapnuto = FALSE;
    SetUserObjectInformationW(GetCurrentProcess(), UOI_TIMERPROC_EXCEPTION_SUPPRESSION, &zapnuto, sizeof(BOOL));

    // Step 2: Creating the Window    
    HWND hwnd = CreateWindowEx(
        WS_EX_WINDOWEDGE | WS_EX_TOPMOST,
        jmeno_tridy,
        "Hodiny",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, ROZMER_MIN_W, ROZMER_MIN_H,
        NULL, NULL, hInstance, NULL
    );
    /*zde je vykonán kód ve WM_CREATE*/
    ERRORREP(!hwnd, "Window Creation Failed!");


    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);


    // The Message Loop
    MSG Msg;
    while(GetMessage(&Msg, NULL, 0, 0) > 0)
    {
        TranslateMessage(&Msg);
        DispatchMessage(&Msg);
    }
    return Msg.wParam;
}
#pragma GCC diagnostic pop










LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
static __time64_t old_time = -1;
static struct tm* struct_cas = NULL;

    switch(msg)
    {
        case WM_CREATE: {
            UINT_PTR vysledek = SetTimer(hwnd, ID_TIMER, 200, NULL);
            ERRORREP(!vysledek, "Failed to create timer!");

            if FAILED(vytvor_nezavisle_zdr()) {
                return -1;
            }

            barvy_init(hwnd, ID_TIMER_BARVY);
            break;
        }

        case WM_DPICHANGED: {
            RECT* nove_okno = (RECT*)lParam;
            SetWindowPos(
                hwnd, NULL, 
                nove_okno->left, nove_okno->top, 
                nove_okno->right - nove_okno->left,
                nove_okno->bottom - nove_okno->top,
                SWP_NOZORDER | SWP_NOACTIVATE
            );
            break;
        }

        case WM_GETMINMAXINFO: {
            LPMINMAXINFO info = (LPMINMAXINFO) lParam;
            info->ptMinTrackSize.x = prepocti_pro_dpi(ROZMER_MIN_W, hwnd);
            info->ptMinTrackSize.y = prepocti_pro_dpi(ROZMER_MIN_H, hwnd);
            break;
        }

        case WM_SIZE: {
            resize(hwnd);
            return DefWindowProc(hwnd, msg, wParam, lParam);
        }

        case WM_TIMER: {
            __time64_t new_time;
            _time64(&new_time);

            if (new_time != old_time) {
                old_time = new_time;

                struct_cas = _localtime64(&new_time);
                InvalidateRect(hwnd, NULL, FALSE);
                break;
            }
            
            break;
        }

        case WM_PAINT: {
            vykresli(hwnd, struct_cas);
            break;
        }

        case WM_CLOSE:
            DestroyWindow(hwnd);
        break;
        case WM_DESTROY:
            KillTimer(hwnd, ID_TIMER);
            
            uvolni_zdr();
            uvolni_nezavisle_zdr();
            barvy_end(hwnd);
            
            PostQuitMessage(0);
        break;

        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}