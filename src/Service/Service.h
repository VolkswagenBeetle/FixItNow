#pragma once
#include "../Angajati/Angajat.h"
#include "../Angajati/Tehnician.h"
#include "../Angajati/Receptioner.h"
#include "../Angajati/Supervizor.h"
#include "../Electrocasnice/Electrocasnic.h"
#include "../Electrocasnice/Televizor.h"
#include "../Electrocasnice/Frigider.h"
#include "../Electrocasnice/MasinaSpalat.h"
#include "Cerere.h"
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include "../misc/split.h"
#include "../misc/timestamp.h"
#include "../Angajati/AngajatFactory.h"
#include "../Electrocasnice/ElectrocasnicFactory.h"
#include <thread>
#include <chrono>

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
        void dezangajeaza(int id);
        void adauga_electrocasnic(Electrocasnic* e);
        void scoate_electrocasnic(Electrocasnic* e);
        void adauga_cerere(Cerere* c);
        bool tehnician_eligibil(Tehnician* t, Cerere* c);
        Tehnician* cauta_tehnician(Cerere*c);
        bool min_angajati();
        void simuleaza_tic();
        bool exista_in_catalog(const Electrocasnic* e);
        void incarca_date(ifstream& f);
        double get_pret_catalog(string, string);
        void modifica_angajat(Angajat *a);
        void afisare_dupa_CNP(string cnp);
        void afisare_lista_angajati();
};