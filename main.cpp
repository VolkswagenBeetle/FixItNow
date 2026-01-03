#include <iostream>
#include <vector>
#include <string>
#include <thread> // Pentru sleep (optional, daca vrei pauza reala)
#include <chrono> // Pentru unitati de timp

#include "Cerere.h"
#include "Tehnician.h"
#include "Frigider.h"
#include "Televizor.h"

using namespace std;

int main() {
    cout << "=== TESTARE LOGICA CERERE SI SIMULARE ===\n\n";

    // 1. Pregatim un Tehnician (avem nevoie de el pentru asignare)
    int dataAngajare[] = {15, 3, 2020};
    Tehnician* t1 = new Tehnician("Ionescu", "Vasile", "1860314289003", dataAngajare, "Bucuresti");

    // ==========================================================
    // CAZUL 1: CERERE VALIDA (Frigider vechi, Complexitate medie)
    // ==========================================================
    cout << "--- SCENARIU 1: Reparatie Standard ---\n";
    
    // Frigider din 2016 (Vechime aprox 10 ani in 2026) -> Durata mare
    Electrocasnic* frigider = new Frigider("Arctic", "OldModel", 2016, 1000.0, true);
    
    // Complexitate 2
    // Calcul estimat: Vechime (10) * Complexitate (2) = 20 ticuri durata
    Cerere* cerere1 = new Cerere(frigider, 2);

    // Afisam starea initiala
    cout << "[Initial] " << *cerere1; 

    // Asignam tehnicianul
    cout << "\n-> Asignam tehnicianul Ionescu Vasile...\n";
    cerere1->asigneaza_tehnician(t1);
    
    cout << "[Dupa Asignare] " << *cerere1;

    // Simulam trecerea timpului (procesam ticurile)
    cout << "\n-> Incepe reparatia (Simulare rapida)...\n";
    while (cerere1->get_status() != "FINALIZATA") {
        cerere1->proceseaza_tic();
        
        // Afisam din cand in cand sau doar la final
        // Daca vrei sa vezi live scaderea, decomenteaza linia de mai jos:
        // cout << "Tic procesat... Ramas: " << cerere1->getTimpRamas() << endl; 
    }

    cout << "[Final] " << *cerere1;
    cout << "STATUS FINAL: " << cerere1->get_status() << endl;


    // ==========================================================
    // CAZUL 2: CERERE IMPOSIBILA (Complexitate 0)
    // ==========================================================
    cout << "\n\n--- SCENARIU 2: Aparat Ireparabil ---\n";

    Electrocasnic* tv = new Televizor("Samsung", "Broken", 2023, 2000.0, 108);
    
    // Complexitate 0 inseamna ireparabil
    Cerere* cerere2 = new Cerere(tv, 0);

    cout << *cerere2; // Ar trebui sa afiseze status IMPOSIBILA

    cout << "-> Incercam sa asignam fortat un tehnician...\n";
    try {
        cerere2->asigneaza_tehnician(t1);
    }
    catch (const exception& e) {
        cout << "[EXCEPTIE PRINSA] " << e.what() << endl;
    }

    // ==========================================================
    // CLEANUP
    // ==========================================================
    delete t1;
    delete cerere1; // Asta sterge automat si frigiderul din interior
    delete cerere2; // Asta sterge automat si tv-ul

    return 0;
}