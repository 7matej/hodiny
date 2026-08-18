#pragma once


#define ERRORREP(podminka, chyba) \
    if(podminka) {  \
        MessageBox(NULL, chyba, "Error!", MB_ICONEXCLAMATION | MB_OK);    \
    }   


/*rozložení*/
#define MIN_W 300
#define MIN_H 500
#define TEXT_H 50
#define OKRAJ 50
#define MEZERA 50


/*ID*/
#define ID_CAS 101
#define ID_TIMER 102