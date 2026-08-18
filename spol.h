#pragma once

#include <stdlib.h>

#define ERRORRET(podminka, chyba) \
    if(podminka) {  \
        MessageBox(NULL, chyba, "Error!", MB_ICONEXCLAMATION | MB_OK);    \
        exit(1);   \
    }   


/*rozložení*/
#define OKRAJ 50
#define VYSKA 50
#define SIRKA 200


/*ID*/
#define ID_CAS 101
#define ID_TIMER 102