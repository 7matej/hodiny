#pragma once

#include <windows.h>

#define FONT_SIZE 12

HFONT vytvor_font(void);
/*vytvoří font / vrátí uložený font*/

void znic_font(void);
/*uvolní zdroje*/