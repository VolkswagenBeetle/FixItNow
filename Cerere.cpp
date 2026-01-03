#include "Cerere.h"

int Cerere::current_ID = 101;

string genereaza_timestamp()
{
    time_t now = time(0); //nr de secunde de la Unix Epoch
    tm *time_now = localtime(&now); //conversia
    char buffer[32];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", time_now);
    return string(buffer);
}

Cerere::Cerere(Electrocasnic* e, int c) 
       :ID(current_ID++), ec(e), complexitate(c), tehnician_asignat(nullptr)

{
    timestamp = genereaza_timestamp();
    ETA = calculeaza_ETA();
    timp_ramas = ETA;
    pret = calculeaza_pret();
}

Cerere::~Cerere()
{
    if (ec != nullptr) delete ec;
}