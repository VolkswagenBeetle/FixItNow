#include <iostream>
#include <thread> // Pentru sleep
#include <chrono> // Pentru secunde
#include <vector>

// Includem toate headerele necesare
#include "src/Service/Service.h"
#include "src/Angajati/Tehnician.h"
#include "src/Angajati/Receptioner.h"
#include "src/Electrocasnice/Frigider.h"
#include "src/Electrocasnice/MasinaSpalat.h"
#include "src/Electrocasnice/Televizor.h"
#include "src/Service/Cerere.h"

using namespace std;

int main()
{
    // 1. Obtinem instanta unica de Service
    Service* service = Service::getService();

    // Data curenta pentru angajare (zi, luna, an)
    int data_azi[3] = {15, 1, 2024};
    int data_nastere[3] = {1, 1, 1990}; // Doar orientativ, constructorul ia din CNP

    cout << "=== ETAPA 1: RECRUTARE PERSONAL ===" << endl;

    // --- TEHNICIAN 1: Expert in Frigidere Arctic si Masini de Spalat Samsung ---
    // CNP Valid (calculat pentru cifra de control 7): 1900101123457
    Tehnician* t1 = new Tehnician("Popescu", "Ion", "1730117417286", data_azi, "Bucuresti");
    t1->adauga_lista_electrocasnice("Frigider Arctic");
    t1->adauga_lista_electrocasnice("MasinaSpalat Samsung");
    service->angajeaza(t1);

    Receptioner* r1 = new Receptioner("Robert", "Lascu", "1730117417286", data_azi, "Bucuresti");
    service->angajeaza(r1);

    // --- TEHNICIAN 2: Expert in Televizoare LG si Frigidere Beko ---
    // CNP Valid (calculat pentru cifra de control 1): 1850520123451
    Tehnician* t2 = new Tehnician("Ionescu", "Vasile", "1730117264552", data_azi, "Ilfov");
    t2->adauga_lista_electrocasnice("Televizor LG");
    t2->adauga_lista_electrocasnice("Frigider Beko");
    service->angajeaza(t2);

    cout << endl << "=== ETAPA 2: CONFIGURARE CATALOG ===" << endl;
    // Cream cateva obiecte pentru a le folosi in cereri
    // (In mod normal Service-ul ar putea gestiona o lista de produse suportate)
    Frigider* f_arctic = new Frigider("Arctic", "A+", 2020, 1500.0, true);
    Televizor* tv_lg = new Televizor("LG", "OLED", 2022, 3000.0, 125.0);
    MasinaSpalat* ms_samsung = new MasinaSpalat("Samsung", "EcoBubble", 2019, 2000.0, 7.5);
    
    // Un aparat pe care nu stie nimeni sa il repare (testam cazul imposibil)
    Televizor* tv_sony = new Televizor("Sony", "Bravia", 2023, 5000.0, 150.0);

    // Le adaugam in "inventarul" service-ului (optional, depinde de implementarea ta)
    service->adauga_electrocasnic(f_arctic);
    service->adauga_electrocasnic(tv_lg);

    cout << endl << "=== ETAPA 3: START SIMULARE (Ctrl+C pentru stop) ===" << endl;

    int tick = 0;
    while (true)
    {
        cout << "\n--- [ TIC " << tick << " ] ---" << endl;

        // SCENARIU: Generam cereri la momente diferite
        
        // La ticul 1: Vine o cerere pentru Frigider Arctic (t1 stie)
        if (tick == 1) {
            cout << ">> CLIENT NOU: Am probleme cu Frigiderul Arctic!" << endl;
            // Cerere(Produs, Complexitate/Durata)
            // Atentie: trimitem o COPIE a produsului sau pointerul (depinde cum vrei sa gestionezi memoria)
            // Aici trimitem pointerul direct.
            service->adauga_cerere(new Cerere(f_arctic, 3)); 
        }

        // La ticul 3: Vine o cerere pentru TV LG (t2 stie)
        if (tick == 3) {
            cout << ">> CLIENT NOU: Televizorul LG nu se aprinde!" << endl;
            service->adauga_cerere(new Cerere(tv_lg, 2)); 
        }

        // La ticul 4: Vine o cerere pentru TV Sony (NIMENI nu stie)
        if (tick == 4) {
            cout << ">> CLIENT NOU: Am un Sony, reparati?" << endl;
            service->adauga_cerere(new Cerere(tv_sony, 5));
        }
        
        // La ticul 5: Alta cerere pentru t1 (sa vedem daca se aglomereaza)
        if (tick == 5) {
            cout << ">> CLIENT NOU: Masina de spalat Samsung face zgomot!" << endl;
            service->adauga_cerere(new Cerere(ms_samsung, 4));
        }

        // --- MOTORUL SIMULARII ---
        service->simuleaza_tic();

        // Pauza pentru efect vizual
        std::this_thread::sleep_for(std::chrono::seconds(1));
        tick++;
        
        // Oprim simularea dupa 15 ticuri sa nu rulam la infinit
        if (tick > 15) break; 
    }

    cout << "\n=== SIMULARE INCHEIATA ===" << endl;
    return 0;
}