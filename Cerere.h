#pragma once
#include "Electrocasnic.h"
#include "Tehnician.h"
#include <iostream>
#include <string>
#include <ctime>

class Cerere
{
    private:
        static int current_ID;
        const int ID;
        Tehnician* tehnician_asignat;
        Electrocasnic* ec;
        string timestamp;
        int complexitate;
        double ETA;
        double timp_ramas;
        double pret;
    public:
        double calculeaza_ETA(){return (ec->calculeaza_vechime() * complexitate);}
        double calculeaza_pret(){return (ec->getPret() * ETA);}
        Cerere(Electrocasnic*, int);
        ~Cerere();
};  