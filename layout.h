#pragma once

#include <windows.h>

struct bod {
    int x,y;
};

struct layout {
    RECT text;
    struct bod cif_center;
    int R;
};

extern struct layout layout;

void spocitej_layout(HWND hwnd);
/*uloží layout do glob. proměnné na základě velikosti okna*/