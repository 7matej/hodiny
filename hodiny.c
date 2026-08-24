#include <windows.h>
#include <time.h>

#include "grafika.h"
#include "rozmery.h"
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
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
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
        CW_USEDEFAULT, CW_USEDEFAULT, puvodni.min_w, puvodni.min_h,
        NULL, NULL, hInstance, NULL);

    ERRORREP(!hwnd, "Window Creation Failed!");

    /*zde je vykonák kód ve WM_CREATE*/

    rozmery_init(hwnd);
    uprav_rozmery_okna(hwnd);

    zacni_kreslit();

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










LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
static __time64_t old_time = -1;
static struct tm* struct_cas = NULL;

    switch(msg)
    {
        case WM_CREATE: {
            UINT_PTR vysledek = SetTimer(hwnd, ID_TIMER, 200, NULL);
            ERRORREP(!vysledek, "Failed to create timer!");
            break;
        }

        case WM_DPICHANGED: {
            zmen_dpi(hwnd, (RECT*)lParam, LOWORD(wParam));
            break;
        }

        case WM_GETMINMAXINFO: {
            LPMINMAXINFO info = (LPMINMAXINFO) lParam;
            info->ptMinTrackSize.x = rozmery.min_w;
            info->ptMinTrackSize.y = rozmery.min_h;
            break;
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
            if (struct_cas) {
                vykresli(hwnd, struct_cas);
                break;
            }
            return DefWindowProc(hwnd, msg, wParam, lParam);
        }

        case WM_CLOSE:
            DestroyWindow(hwnd);
        break;
        case WM_DESTROY:
            KillTimer(hwnd, ID_TIMER);
            ukonci_kresleni();
            PostQuitMessage(0);
        break;

        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}