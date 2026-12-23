#pragma once

#define ROZMER_OKRAJ    50
#define ROZMER_MEZERA   50
#define ROZMER_TEXT_H   50

#define ROZMER_FONT_H   36

#define ROZMER_MIN_W    300
#define ROZMER_MIN_H    500


#define ROZMER_SEK      1
#define ROZMER_MIN      0.9
#define ROZMER_HOD      0.4

#define ROZMER_T_SEK    0.02
#define ROZMER_T_MIN    0.03
#define ROZMER_T_HOD    0.05

#define ROZMER_R_T      0.035
#define ROZMER_R_t      0.015

#define ROZMER_R_K      0.04
#define ROZMER_R_k      0.02

#define PRESAH          0.13



struct bod {
    float x,y;
};
struct obdelnik {
    float x, y, h, w;
};

struct layout {
    struct obdelnik text;
    struct bod cif_center;
    float R;
};

extern struct layout layout;

void spocitej_layout(float width, float heigh);
/*uloží do glob. proměnné layout spočtený na základě velikosti okna*/

int prepocti_pro_dpi(int x, HWND hwnd);
/*přepočte rozměr v pixelech při dpi 96 na rozměr v pixel při aktuálním dpi okna*/