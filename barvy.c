#include <windows.h>
#include <dwmapi.h>
#include <stdbool.h>

#include "spol.h"
#include "objekty.h"
#include "barvy.h"

static HANDLE event;
static HKEY klic;
static UINT_PTR id;
bool tmavy_rezim;


static void zjisti_hodnotu(HWND hwnd);
VOID casovac(HWND hwnd, UINT msg, UINT_PTR id, DWORD cas);


/*nastavení tmavého režimu je uloženo v registru pod cestou
HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Themes\Personalize\AppsUseLightTheme
aplikace sleduje změny pomocí RegNotifyChangeKeyValue a Timeru
*/


void barvy_init(HWND hwnd, UINT_PTR reservovane_id) {
    LSTATUS st = RegOpenKeyEx(
        HKEY_CURRENT_USER,
        "Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        0,
        KEY_NOTIFY | KEY_QUERY_VALUE,
        &klic
    );
    if (st != ERROR_SUCCESS) {return;}

    event = CreateEvent(NULL, TRUE, FALSE, NULL);
    if (!event) {return;}

    
    zjisti_hodnotu(hwnd);
    
    if (SetTimer(hwnd, reservovane_id, 1500, &casovac)){
        id = reservovane_id;
    }
}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"

VOID casovac(HWND hwnd, UINT msg, UINT_PTR id, DWORD cas) {
    if (WaitForSingleObject(event, 0) == WAIT_OBJECT_0) {
        zjisti_hodnotu(hwnd);
    }
}
#pragma GCC diagnostic pop


static void zjisti_hodnotu(HWND hwnd) {
    DWORD hodnota = 0;
    DWORD velikost = sizeof(hodnota);
    LSTATUS st = RegGetValue(klic, NULL, "AppsUseLightTheme", RRF_RT_REG_DWORD, NULL, &hodnota, &velikost);

    if (st != ERROR_SUCCESS) {
        tmavy_rezim = false;
    }
    tmavy_rezim = !hodnota;

    
    /*povolí černý rám při tmavém režimu*/
    BOOL povolit = tmavy_rezim;
    DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &povolit, sizeof(povolit));


    ResetEvent(event);
    st = RegNotifyChangeKeyValue(klic, FALSE, REG_NOTIFY_CHANGE_LAST_SET, event, TRUE);
    ERRORREP(st != ERROR_SUCCESS, "Failed to subscribe to theme change")
}


void barvy_end(HWND hwnd) {
    if (klic) {
        RegCloseKey(klic);
    }
    if (event) {
        CloseHandle(event);
    }
    if (id) {
        KillTimer(hwnd, id);
    }
}