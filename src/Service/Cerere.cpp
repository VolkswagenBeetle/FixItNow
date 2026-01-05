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
    if (complexitate == 0)
        status = "IMPOSIBIL";
    else
        status = "DEPUSA";
    timestamp = genereaza_timestamp();
    ETA = calculeaza_ETA();
    timp_ramas = ETA;
    pret = calculeaza_pret();
}

Cerere::~Cerere()
{
    if (ec != nullptr) delete ec;
}

void Cerere::asigneaza_tehnician(Tehnician *tech)
{
    if(status != "IMPOSIBIL")
    {
        tehnician_asignat = tech;
        status = "ASIGNATA";
    }
    else
        throw invalid_argument("Cererea este imposibila - Produs nereparabil");
}

void Cerere::proceseaza_tic()
{
    if (status == "ASIGNATA" && timp_ramas > 0)
        timp_ramas--;
    if (timp_ramas == 0)
        status = "FINALIZATA";
}

ostream& operator<<(ostream& o, const Cerere& c) {
    o << "-----" << c.timestamp << "-----" << endl;
    o << "Cerere #" << c.ID << endl;
    o << "Status: ";
    if (c.status == "DEPUSA") o << "In Asteptare";
    else if (c.status == "ASIGNATA") 
    {
            o << "Lucrata de: ";
            if (c.tehnician_asignat) 
                o << "Tehnician (ID " << c.tehnician_asignat->get_ID() << ")"; 
            else 
                o << "NECUNOSCUT";
    }
    else if (c.status == "FINALIZATA") o << "Finalizata";
    else
        o << "IMPOSIBILA";
    o << endl << "###Timp ramas: " << c.timp_ramas << " ticuri###" << endl;
    return o;
}

const Electrocasnic* Cerere::getElectrocasnic() const
{
    return ec;
}