#include <windows.h>
#include <time.h>

#include "grafika.h"
#include "text.h"
#include "spol.h"

const char g_szClassName[] = "HodinyHlOkno";
HINSTANCE hInstance_g;
POINT minvelikost;

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
    LPSTR lpCmdLine, int nCmdShow)
{
    hInstance_g = hInstance;

    WNDCLASSEX wc;
    HWND hwnd;
    MSG Msg;

    //Step 1: Registering the Window Class
    wc.cbSize        = sizeof(WNDCLASSEX);
    wc.style         = 0;
    wc.lpfnWndProc   = WndProc;
    wc.cbClsExtra    = 0;
    wc.cbWndExtra    = 0;
    wc.hInstance     = hInstance;
    wc.hIcon         = LoadIcon(NULL, IDI_APPLICATION);
    wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
    wc.lpszMenuName  = NULL;
    wc.lpszClassName = g_szClassName;
    wc.hIconSm       = LoadIcon(NULL, IDI_APPLICATION);

    ERRORREP(!RegisterClassEx(&wc), "Window Registration Failed!");


    // Step 2: Creating the Window
    /*výpočet velikosti okna*/
    RECT rct = {0, 0, TEXT_W + 2*OKRAJ, TEXT_H + CIF_H + 2*OKRAJ + MEZERA};
    AdjustWindowRect(&rct, WS_OVERLAPPEDWINDOW, FALSE);
    minvelikost.x = rct.right-rct.left;
    minvelikost.y = rct.bottom-rct.top;

    hwnd = CreateWindowEx(
        WS_EX_CLIENTEDGE,
        g_szClassName,
        "Hodiny",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, minvelikost.x, minvelikost.y,
        NULL, NULL, hInstance, NULL);

    ERRORREP(!hwnd, "Window Creation Failed!");


    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);


    // The Message Loop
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
static HWND hwnd_cas = 0;
static __time64_t old_time = -1;
static struct tm* struct_cas = NULL;

    switch(msg)
    {
        case WM_CREATE: {
            hwnd_cas = CreateWindowEx(
                0,
                "STATIC",
                "",
                WS_CHILD | WS_VISIBLE | SS_CENTER,
                OKRAJ, OKRAJ + CIF_H + MEZERA, TEXT_W, TEXT_H,
                hwnd,
                (HMENU) ID_CAS,
                hInstance_g,
                NULL
            );
            ERRORREP(!hwnd_cas, "Failed to create static!");
            SendMessage(hwnd_cas, WM_SETFONT, (WPARAM)vytvor_font(), FALSE);


            UINT_PTR vysledek = SetTimer(hwnd, ID_TIMER, 200, NULL);
            ERRORREP(!vysledek, "Failed to create timer!");

            zacni_kreslit();
            
            break;
        }

        case WM_CTLCOLORSTATIC: {
            HDC hdcStatic = (HDC) wParam;
            SetTextColor(hdcStatic, GetSysColor(COLOR_WINDOWTEXT));
            SetBkMode(hdcStatic, TRANSPARENT);
            return (HRESULT)GetSysColorBrush(COLOR_WINDOW);
        }

        case WM_GETMINMAXINFO: {
            LPMINMAXINFO info = (LPMINMAXINFO) lParam;
            info->ptMinTrackSize = minvelikost;
            break;
        }

        case WM_TIMER: {
            __time64_t new_time;
            _time64(&new_time);

            if (new_time != old_time) {
                old_time = new_time;

                char buffer[10];
                struct_cas = _localtime64(&new_time);
                strftime(buffer, 9, "%H:%M:%S", struct_cas);

                SendMessage(hwnd_cas, WM_SETTEXT, 0, (LPARAM)buffer);
                InvalidateRect(hwnd, NULL, TRUE);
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
            znic_font();
            PostQuitMessage(0);
        break;

        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}