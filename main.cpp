#include <iostream>
#include <fstream>
#include <string>
#include <limits> // Pentru curatarea bufferului cin
#include <thread>
#include <chrono>

#include "src/Service/Service.h"
#include "src/Electrocasnice/ElectrocasnicFactory.h"

using namespace std;

// Functie pentru pauza
void afiseaza_meniu() {
    cout << "\n==========================================" << endl;
    cout << "   SERVICE ELECTROCASNICE - MENIU PRINCIPAL" << endl;
    cout << "==========================================" << endl;
    cout << "1. Incarca date (Angajati, Catalog, Cereri)" << endl;
    cout << "2. Adauga o Cerere noua (Manual)" << endl;
    cout << "3. Simuleaza UN SINGUR Tic (Pas cu Pas)" << endl;
    cout << "4. Simuleaza N Tic-uri (Auto-Run)" << endl;
    cout << "5. Afiseaza Status Curent (Ruleaza tic fara procesare)" << endl;
    cout << "0. Iesire" << endl;
    cout << "==========================================" << endl;
    cout << "Optiunea dvs: ";
}

int main() {
    Service* service = Service::getService();
    while(true)
        service->meniu();
    return 0;
}