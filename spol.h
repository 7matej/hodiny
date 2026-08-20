#pragma once


#define ERRORREP(podminka, chyba) \
    if(podminka) {  \
        MessageBox(NULL, chyba, "Error!", MB_ICONERROR | MB_OK);    \
}   


/*ID*/
#define ID_MANIFEST 1

#define ID_CAS 101
#define ID_TIMER 102