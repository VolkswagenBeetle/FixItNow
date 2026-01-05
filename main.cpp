#include <iostream>
#include <fstream>
#include <thread> 
#include <chrono> 
#include <vector>

#include "src/Service/Service.h"

using namespace std;

int main()
{
    // 1. Obtinem instanta unica de Service
    Service* service = Service::getService();

    cout << "=== ETAPA 1: INCARCARE DATE DIN FISIER ===" << endl;

    ifstream f("tests/test1.txt");
    
    if (!f.is_open()) {
        cout << "[EROARE CRITICA] Nu s-a putut deschide fisierul test1/date.txt" << endl;
        return 1;
    }

    service->incarca_date(f);

    cout << endl << "=== ETAPA 2: START SIMULARE (Ctrl+C pentru stop) ===" << endl;
    cout << "Cererile au fost incarcate in coada de asteptare." << endl;

    int tick = 0;
    while (true)
    {
        cout << "\n--- [ TIC " << tick << " ] ---   " << genereaza_timestamp() << endl;

       
        service->simuleaza_tic();

        // Pauza pentru efect vizual
        std::this_thread::sleep_for(std::chrono::seconds(1));
        tick++;
        
        // Oprim simularea dupa 15 ticuri sa nu rulam la infinit
        if (tick > 15) {
            cout << "\nLimita de timp atinsa." << endl;
            break; 
        }
    }

    cout << "\n=== SIMULARE INCHEIATA ===" << endl;
    return 0;
}