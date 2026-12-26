#pragma once
#include <stdbool.h>

extern bool tmavy_rezim;

void barvy_init(HWND hwnd, UINT_PTR reservovane_id);
/*začne sledovat barevný režim systému
nastuvuje glob. proměnnou
vytvoří časovač s id=reservovane_id patřící oknu hwnd
mění barvu neklientské oblasti
*/

void barvy_end(HWND hwnd);
/*uvolní zdroje*/