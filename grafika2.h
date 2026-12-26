#pragma once
#include <windows.h>
#include <time.h>

#ifdef __cplusplus

extern "C" {
#endif

void vykresli(HWND hwnd, struct tm* cas);

#ifdef __cplusplus
}
#endif