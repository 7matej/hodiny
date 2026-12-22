#pragma once
#include <windows.h>


#define ROZMER_OKRAJ    50
#define ROZMER_MEZERA   50
#define ROZMER_TEXT_H   50

#define ROZMER_FONT_H   36

#define ROZMER_MIN_W    300
#define ROZMER_MIN_H    500

#define ROZMER_SEK      0.02
#define ROZMER_MIN      0.03
#define ROZMER_HOD      0.05

#define ROZMER_RV       0.05
#define ROZMER_RI       0.03

#define ROZMER_RR       0.04
#define ROZMER_rr       0.02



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

int prepocti_pro_dpi(int x, HWND hwnd);