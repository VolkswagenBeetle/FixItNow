#pragma once
#include <iostream>

using namespace std;

inline int validare_int(string mesaj)
{
    int valoare;
    while (true) 
    {
        cout << mesaj;
        if (cin >> valoare) 
        {
            cin.ignore(1000, '\n'); 
            return valoare;
        }
        else 
        {
            cout << "   EROARE: Introduceti un numar valid!" << endl;
            cin.clear();
            cin.ignore(1000, '\n'); 
        }
    }
}