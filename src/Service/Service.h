#pragma once
#include "src/Angajati/Angajat.h"
#include "src/Angajati/Tehnician.h"
#include "src/Angajati/Receptioner.h"
#include "src/Angajati/Supervizor.h"
#include "src/Electrocasnice/Electrocasnic.h"
#include "Cerere.h"
#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <sstream>
#include <algorithm>
#include "src/misc/split.h"
#include "src/Angajati/AngajatFactory.h"
#include "src/Electrocasnice/ElectrocasnicFactory.h"

using namespace std;

class Service
{
    private: 
        static Service* service;    //Singleton(avem o singura instanta)
        Service();
        ~Service();
        vector<Angajat*> angajati;
        vector<Electrocasnic*> electrocasnice;
        vector<Cerere*> cereri_depuse;
        vector<Cerere*> cereri_asignate;
        vector<Cerere*> cereri_finalizate;
        vector<Cerere*> cereri_aruncate;
    public:
        static Service* getService();  //acceseaza instanta
        void angajeaza(Angajat* a);
        //de facut dezangajare
        void adauga_electrocasnic(Electrocasnic* e);
        void adauga_cerere(Cerere* c);
        bool tehnician_eligibil(Tehnician* t, Cerere* c);
        Tehnician* cauta_tehnician(Cerere*c);
        void simuleaza_tic();
        bool exista_in_catalog(const Electrocasnic* e);
        void incarca_date(ifstream& f);
};