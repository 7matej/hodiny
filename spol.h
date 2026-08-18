#pragma once


#define ERRORRET(podminka, chyba) \
    if(podminka) {  \
        MessageBox(NULL, chyba, "Error!", MB_ICONEXCLAMATION | MB_OK);    \
    }   


/*rozložení*/
#define OKRAJ 50

#define CIF_H 200
#define CIF_W CIF_H

#define TEXT_H 50
#define TEXT_W CIF_W

#define CIF_CENTER_X  (OKRAJ + CIF_W/2)
#define CIF_CENTER_Y  (OKRAJ + CIF_H/2)


/*ID*/
#define ID_CAS 101
#define ID_TIMER 102