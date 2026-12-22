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

void spocitej_layout(int width, int heigh);
/*uloží do glob. proměnné layout spočtený na základě velikosti okna*/
/*přijímá ukazatel na obdélník vrácený fcí GetClientRect*/