#pragma once
#include "Electrocasnic.h"
#include <iostream>
#include <string>
#include <ctime>

class Cerere
{
    int ID;
    Electrocasnic* E;
    time_t timestamp;
    int complexitate;
    double ETA;
    double timp_ramas;
    double pret;
};  