#pragma once

#include <windows.h>
#include <time.h>

void vykresli(HWND hwnd, struct tm* cas);
void zacni_kreslit(void);
void ukonci_kresleni(void);