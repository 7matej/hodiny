#pragma once
#include "stdio.h"

#define ERRORREP(podminka, chyba) \
    if(podminka) {  \
        MessageBox(NULL, chyba, "Error!", MB_ICONERROR | MB_OK);    \
}   

#define SHOW_INT_VAL(description, value, hwnd) \
    {   \
        char buffer[10 + sizeof(value)]; \
        snprintf(buffer, 10 + sizeof(value), "%s = %d", description, (int)(value)); \
        MessageBox(hwnd, buffer, "Info", MB_ICONINFORMATION | MB_OK); \
    }

#define MAX(x, y) ((x) > (y) ? (x) : (y))
#define MIN(x, y) ((x) > (y) ? (y) : (x))

/*ID*/
#define ID_MANIFEST 1

#define ID_TIMER_BARVY 101
#define ID_TIMER 102