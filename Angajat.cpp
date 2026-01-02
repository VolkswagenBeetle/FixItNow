#include "Angajat.h"
#include <ctime>

int Angajat::current_ID = 1;

void Angajat::set_nume(string s)
{
    nume = s;
}

void Angajat::set_data_angajare(int d[3])
{
    for (int i = 0; i < 3; i++)
        data_angajare[i] = d[i];
}

Angajat::Angajat() : ID(current_ID++), nume(""), prenume(""), CNP(0), oras_domiciliu("")
{
    set_data_angajare(NULL);
}

Angajat::Angajat(string n, string p, string c, int d[], string o) 
        :ID(current_ID++), nume(n), prenume(p), CNP(c), oras_domiciliu(o)
{
    set_data_angajare(d);
    //DE FACUT CNP
    //DE FACUT EXCEPTIONS(nume,pren,varsta)
}

Angajat::~Angajat()
{
    current_ID--;
}

int Angajat::get_vechime_ani() const
{
    time_t now = time(0); //nr de secunde de la Unix Epoch
    tm *time_now = localtime(&now); //conversia
    int vechime = time_now->tm_year + 1900 - data_angajare[2];
    if((time_now->tm_mon + 1) < data_angajare[1]||
       ((time_now->tm_mon + 1) == data_angajare[1] && time_now->tm_mday < data_angajare[0]))
            vechime--; // scadem un an daca nu a fost completat
    return vechime;
}

const double Angajat::get_bonusFidelitate() const
{
    return 0.05 * int(get_vechime_ani() / 3);
}

const double Angajat::get_salariu() const
{
    double sum = SALARIU_BAZA + get_bonusFidelitate();
    if(oras_domiciliu != "Bucuresti")
        sum += 400;
    return sum;
} 

void Angajat::afisare(ostream &o) const
{
    o << "ID: " << ID << endl;
    o << "Nume: " << nume << ' ' << prenume << endl;
    o << "CNP: " << CNP << endl;
    o << "Data Angajare: ";
    for (int i = 0; i < 2; i++)
        o << data_angajare[i] << '.';
    o << endl;
    o << "Domiciliu: "<< oras_domiciliu << endl;
    o << "Salariu: " << get_salariu() << " RON" << endl;
}   

ostream& operator<<(ostream &o, const Angajat& a)
{
    a.afisare(o);
    return o;
}