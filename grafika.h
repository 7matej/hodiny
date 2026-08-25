#pragma once

#include <windows.h>
#include <time.h>


void vykresli(HWND hwnd, struct tm* cas);
/*vykreslí obrázek analogových hodin ukazujících daný čas*/
/*a pod němi text digitálně*/

void ukonci_kresleni(void);
/*uvolní zdroje*/

void dpi_zmeneno(void);
/*obnoví objekty ovlivněné změnou dpi*/