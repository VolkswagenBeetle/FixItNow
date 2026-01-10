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
#include "../misc/clearscreen.h"
#include <map>
#include "../misc/validare_int.h"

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
        int tics = 0;
    public:
        static Service* getService();  //acceseaza instanta
        void angajeaza(Angajat* a);
        void dezangajeaza(int id);
        void adauga_electrocasnic(Electrocasnic* e);
        void scoate_electrocasnic(Electrocasnic* e);
        void adauga_cerere(Cerere* c);
        void afisare_lista_electrocasnice();
        bool tehnician_eligibil(Tehnician* t, Cerere* c);
        Tehnician* cauta_tehnician(Cerere*c);
        bool min_angajati();
        void afiseaza_tic();
        void simuleaza_tic();
        bool exista_in_catalog(const Electrocasnic* e);
        void incarca_date(string nume_fisier);
        double get_pret_catalog(string, string);
        void modifica_angajat(Angajat *a);
        void afisare_dupa_CNP(string cnp);
        void afisare_lista_angajati();
        void afisare_status_curent();
        void afisare_optiuni();
        void meniu();
        void generare_raport_top_3();
        void generare_raport_electrocasnice();
        void generare_rapoarte();
        void meniu_angajati();
        void meniu_electrocasnice();
        void afisare_produse_finalizate();
        void afisare_produse_aruncate();
        void afisare_lista_cereri();
        void cerere_noua();
};