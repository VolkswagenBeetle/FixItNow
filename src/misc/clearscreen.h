#pragma once
#include <stdlib.h>

inline void clear_screen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

//functie de curatare a ecranului pentru windows / linux