#include "Receptioner.h"

void Receptioner::adauga_lista_ID(int ID)
{
    lista_ID.push_back(ID);
}

const vector<int> &Receptioner::get_lista_ID() const
{
    return lista_ID;
}

Receptioner::Receptioner() : Angajat(){}

Receptioner::Receptioner(string n, string p, string c, int d[], string o)
            :Angajat(n, p, c, d, o){}

const double Receptioner::get_salariu() const
{
    return Angajat::get_salariu();
} 

void Receptioner::afisare(ostream &o) const
{
    cout << getTip() << endl;
    Angajat::afisare(o);
    o << "Lista ID: ";
    bool primul = true;
    for (const auto& i : lista_ID)
    {
        if(!primul)
            o << ", ";
        o << i;
        primul = false;
    }
    cout << endl << endl;
}