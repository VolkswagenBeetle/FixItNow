#include <iostream>
#include <fstream>
#include <string>
#include <limits> // Pentru curatarea bufferului cin
#include <thread>
#include <chrono>

#include "src/Service/Service.h"
#include "src/Electrocasnice/ElectrocasnicFactory.h"

using namespace std;

// Functie helper pentru a curata consola (Cross-platform basic)
void clear_screen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

// Functie pentru pauza
void wait_enter() {
    cout << "\n[Apasati ENTER pentru a continua...]";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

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
    int optiune;
    bool running = true;
    int tick_global = 0;

    while (running) {
        clear_screen();
        cout << "--- TIC CURENT: " << tick_global << " ---" << endl;
        afiseaza_meniu();
        
        if (!(cin >> optiune)) {
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (optiune) {
            case 1: {
                // INCARCARE DATE
                string nume_fisier;
                cout << "Introduceti numele fisierului (ex: tests/scenariu_intens.csv): ";
                cin >> nume_fisier;
                
                ifstream f(nume_fisier);
                if (f.is_open()) {
                    service->incarca_date(f);
                    cout << ">>> Date incarcate cu succes!" << endl;
                } else {
                    cout << ">>> EROARE: Nu s-a putut deschide fisierul!" << endl;
                }
                wait_enter();
                break;
            }

            case 2: {
                // ADAUGARE CERERE MANUAL
                cout << "\n--- Adaugare Cerere Noua ---" << endl;
                string tip, marca, model, an, pret, complexitate;
                
                // Citim string-uri ca sa folosim Factory-ul tau destept
                cout << "Tip (Frigider/Televizor/MasinaSpalat): "; cin >> tip;
                cout << "Marca: "; cin >> marca;
                cout << "Model: "; cin >> model;
                cout << "An Fabricatie: "; cin >> an;
                cout << "Pret Produs: "; cin >> pret;
                cout << "Complexitate Reparatie (1-10): "; cin >> complexitate;

                // Construim o linie CSV simulata
                // Format: Tip,Marca,Model,An,Pret,X,Complexitate
                // (X e un placeholder pentru campuri specifice gen diagonala, punem 0 momentan)
                string linie_csv = tip + "," + marca + "," + model + "," + an + "," + pret + ",0," + complexitate;

                try {
                    // Cream electrocasnicul folosind Factory (pentru validare si pret)
                    Electrocasnic* e = ElectrocasnicFactory::creareElectrocasnic(linie_csv);
                    
                    // Cream si adaugam cererea
                    // Nota: Factory citeste ultimul element ca fiind complexitate doar daca stie logica,
                    // dar aici e mai sigur sa o luam manual sau sa ne bazam pe factory.
                    // Varianta sigura: Cream cererea manual cu pointerul e si complexitatea int.
                    
                    Cerere* c = new Cerere(e, stoi(complexitate));
                    service->adauga_cerere(c);
                } 
                catch (const exception& e) {
                    cout << ">>> EROARE: Date invalide! (" << e.what() << ")" << endl;
                }
                wait_enter();
                break;
            }

            case 3: {
                // SIMULARE 1 TIC
                cout << "\n>>> Rulare Tic #" << tick_global << "..." << endl;
                service->simuleaza_tic();
                tick_global++;
                wait_enter();
                break;
            }

            case 4: {
                // SIMULARE N TICURI
                int n;
                cout << "Cate ticuri vreti sa simulati? ";
                cin >> n;
                for(int i=0; i<n; i++) {
                    cout << "\n--- [ TIC " << tick_global << " ] ---" << endl;
                    service->simuleaza_tic();
                    tick_global++;
                    std::this_thread::sleep_for(std::chrono::milliseconds(200)); // Mica pauza vizuala
                }
                cout << "\n>>> Simulare completa." << endl;
                wait_enter();
                break;
            }

            case 5: {
                // STATUS (Afisam cozile curente fara sa avansam timpul)
                // Poti implementa o metoda separata 'afiseaza_status' in Service, 
                // dar 'simuleaza_tic' afiseaza deja starea. 
                // Putem rula simuleaza_tic dar fara sa avansam contorul nostru local.
                cout << "--- STATUS CURENT ---" << endl;
                service->simuleaza_tic(); 
                cout << "(Atentie: Aceasta actiune a procesat un tic in service)" << endl;
                tick_global++;
                wait_enter();
                break;
            }

            case 0: {
                running = false;
                cout << "La revedere!" << endl;
                break;
            }

            default:
                cout << "Optiune invalida!" << endl;
                wait_enter();
        }
    }

    return 0;
}