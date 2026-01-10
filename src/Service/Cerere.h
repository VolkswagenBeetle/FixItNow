#pragma once
#include "../Electrocasnice/Electrocasnic.h"
#include "../Angajati/Tehnician.h"
#include <iostream>
#include <string>
#include "../misc/timestamp.h"

class Cerere
{
    private:
        static int current_ID;
        const int ID;
        string status;
        Tehnician* tehnician_asignat;
        Electrocasnic* ec;
        string timestamp;
        int complexitate;
        double ETA;
        double timp_ramas; //de facut
        double pret;
    public:
        int getID(){return ID;};
        void set_pret(double p){pret = p;};
        void set_pret_produs(double p){ec->set_pret(p);};
        double get_timp_ramas(){return timp_ramas;};
        string get_status(){return status;};
        string get_timestamp(){return timestamp;};
        const Electrocasnic* getElectrocasnic() const;
        double calculeaza_ETA(){return (ec->calculeaza_vechime() * complexitate);}
        double calculeaza_pret(){return (ec->getPret() * ETA);}
        Cerere(Electrocasnic*, int);
        ~Cerere();
        void asigneaza_tehnician(Tehnician*);
        void proceseaza_tic();
        friend ostream& operator<<(ostream& o, const Cerere& c);
        Tehnician* get_tehnician(){return tehnician_asignat;};
        double get_pret(){return pret;};
        void set_status(string s){status = s;};
        void set_tehnician(Tehnician* t){tehnician_asignat = t;};
};  