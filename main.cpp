#include <iostream>
#include <vector>
#include <string>
#include <stdexcept> // Necesar pentru std::exception, std::invalid_argument

// Includem headerele claselor
#include "Receptioner.h"
#include "Tehnician.h"
#include "Supervizor.h"
#include "Frigider.h"
#include "Televizor.h"
#include "MasinaSpalat.h"

using namespace std;

int main() {
    cout << "==========================================\n";
    cout << "   TESTARE INITIALA - FIX IT NOW SERVICE  \n";
    cout << "==========================================\n\n";

    // --- 1. TESTARE ANGAJATI (Polimorfism cu Exceptii) ---
    cout << "--- GENERARE ECHIPA ---\n";
    
    vector<Angajat*> echipa;

    // Date ajutatoare
    int dataVechime[] = {10, 1, 2020}; 
    int dataNou[] = {1, 1, 2024};

    // -------------------------------------------------------------
    // TENTATIVA 1: Receptioner Valid
    // -------------------------------------------------------------
    try {
        Receptioner* r1 = new Receptioner("Popescu", "Maria", "1901102412383", dataVechime, "Ploiesti");
        r1->adauga_lista_ID(101);
        r1->adauga_lista_ID(102);
        echipa.push_back(r1);
        cout << "[OK] Angajat adaugat: Popescu Maria\n";
    }
    catch (const exception& e) {
        cerr << "[EROARE] Nu s-a putut angaja Receptionerul: " << e.what() << endl;
    }

    // -------------------------------------------------------------
    // TENTATIVA 2: Tehnician Valid
    // -------------------------------------------------------------
    try {
        Tehnician* t1 = new Tehnician("Ionescu", "Vlad", "1901102197643", dataNou, "Bucuresti");
        t1->adauga_lista_electrocasnice("Televizor");
        t1->adauga_lista_electrocasnice("Frigider");
        echipa.push_back(t1);
        cout << "[OK] Angajat adaugat: Ionescu Vlad\n";
    }
    catch (const exception& e) {
        cerr << "[EROARE] Nu s-a putut angaja Tehnicianul: " << e.what() << endl;
    }

    // -------------------------------------------------------------
    // TENTATIVA 3: Supervizor Valid
    // -------------------------------------------------------------
    try {
        Supervizor* s1 = new Supervizor("Georgescu", "Ioana", "1901102192652", dataVechime, "Bucuresti");
        echipa.push_back(s1);
        cout << "[OK] Angajat adaugat: Georgescu Ioana\n";
    }
    catch (const exception& e) {
        cerr << "[EROARE] Nu s-a putut angaja Supervizorul: " << e.what() << endl;
    }

    // -------------------------------------------------------------
    // TENTATIVA 4: Angajat INVALID (Testare Error Handling)
    // -------------------------------------------------------------
    try {
        cout << "-> Incercam adaugarea unui angajat cu CNP gresit (scurt)...\n";
        // CNP "123" este invalid
        Tehnician* tInvalid = new Tehnician("Test", "Eroare", "123", dataNou, "Bucuresti");
        echipa.push_back(tInvalid); // Aici nu se ajunge daca new arunca exceptie
    }
    catch (const exception& e) {
        // Programul prinde eroarea si continua, nu da crash!
        cerr << "[EROARE] Nu s-a putut angaja Tehnicianul de test: " << e.what() << endl;
    }

    cout << "------------------------------------------\n";

    // AFISARE ECHIPA EXISTENTA
    cout << "\n--- LISTA ANGAJATI VALIDATI ---\n";
    for (auto* angajat : echipa) {
        cout << *angajat; 
        cout << "------------------------------------------\n";
    }

    cout << "\nOBSERVATII SALARII:\n";
    cout << "Receptioner (Ploiesti, 2020): Baza(4000) + Fidelitate(2*5%=400) + Transport(400) = 4800 RON\n";
    cout << "Tehnician (Bucuresti, 2024): Baza(4000) = 4000 RON\n";
    cout << "Supervizor (Bucuresti, 2020): Baza(4000) + Fidelitate(400) + Conducere(800) = 5200 RON\n";
    
    // --- 2. TESTARE ELECTROCASNICE ---
    cout << "\n\n--- GENERARE ELECTROCASNICE ---\n";
    
    vector<Electrocasnic*> aparate;

    // Putem pune si aici try-catch daca facem validari la Electrocasnice in viitor
    try {
        aparate.push_back(new Frigider("Arctic", "AK60", 2018, 1200.0, true));
        aparate.push_back(new Televizor("Samsung", "QLED 4K", 2022, 3500.0, 138.5));
        aparate.push_back(new MasinaSpalat("Whirlpool", "Supreme", 2021, 1800.0, 9.0));
    } catch (const exception& e) {
        cerr << "Eroare la electrocasnice: " << e.what() << endl;
    }

    // AFISARE APARATE
    for (auto* aparat : aparate) {
        cout << *aparat;
        cout << "Tip returnat de getTip(): " << aparat->getTip() << endl;
        cout << "..........................................\n";
    }

    // --- 3. CLEANUP (Stergere memorie) ---
    for (auto* a : echipa) delete a;
    for (auto* el : aparate) delete el;

    return 0;
}