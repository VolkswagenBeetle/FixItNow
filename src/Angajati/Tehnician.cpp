#include "Tehnician.h"
#include <vector>

Tehnician::Tehnician() : Angajat(), cereri_active(0){}

Tehnician::Tehnician(string n, string p, string c,
                int d[], string o)
          :Angajat(n, p, c, d, o), cereri_active(0), bonus(0){}

void Tehnician::adauga_lista_electrocasnice(string s)
{
    lista_electrocasnice.push_back(s);
}

const vector<string> &Tehnician::get_lista_electrocasnice() const
{
    return lista_electrocasnice;
}

void Tehnician::adauga_bonus(int b)
{
    bonus += b;
}

const double Tehnician::get_salariu() const
{
    double sum = Angajat::get_salariu();
    sum += bonus;
    return sum;
} 

void Tehnician::adauga_cerere_activa(int ID_cerere)
{
    cereri_active++;
    id_cereri_active.push_back(ID_cerere);
}

void Tehnician::scoate_cerere_activa(int ID_cerere)
{
    cereri_active--;
    for (auto i = id_cereri_active.begin(); i != id_cereri_active.end(); i++)
        if (*i == ID_cerere)
        {
            id_cereri_active.erase(i);
            break;
        }
}

void Tehnician::afisare(ostream &o) const
{
    o << getTip() << endl;
    Angajat::afisare(o);
    o << "Lista Electrocasnice: ";
    bool primul = true;
    for (const auto& i : lista_electrocasnice)
    {
        if(!primul)
            o << ", ";
        o << i;
        primul = false;
    }
    o << endl << endl;
}