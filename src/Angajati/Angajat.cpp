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

bool Angajat::CNP_valid(const string& c)
{
    int CIFRE_CONTROL[12] = {2, 7, 9, 1, 4, 6, 3, 5, 8, 2, 7, 9}; //constanta oficiala
    int s = 0;
    if (c.size() != 13)
        return false;
    for (int i = 0; i < 13; i++)
        if(c[i] < '0' || c[i]> '9')
        return false;
    for (int i = 0; i < 12; i++)
    {
        s += (c[i] - '0') * CIFRE_CONTROL[i];
    }
    if (s % 11 < 10)
        if (c[12] - '0' == s % 11)
            return true;
        else
            return false;
    else
        if (c[12] - '0' == 1)
            return true;
    return false;
}

Angajat::Angajat() : ID(current_ID++), nume(""), prenume(""), CNP(""), oras_domiciliu("")
{}

Angajat::Angajat(string n, string p, string c, int d[], string o) 
        :ID(current_ID++), nume(n), prenume(p), oras_domiciliu(o)
{
    set_data_angajare(d);
    if (this->nume.length() < 3 || this->nume.length() > 30)
    {
        current_ID--;
        throw std::invalid_argument("Eroare: Numele trebuie sa aiba intre 3 si 30 caractere.");
    }

    if (this->prenume.length() < 3 || this->prenume.length() > 30)
    {
        current_ID--;
        throw std::invalid_argument("Eroare: Prenumele trebuie sa aiba intre 3 si 30 caractere.");
    }

    if (CNP_valid(c))
        CNP = c;
    else
    {
        current_ID--; 
        throw invalid_argument("CNP invalid: " + c);
    }

    if(calculeaza_varsta_aprox() < 16)
    {
        current_ID--;
        throw invalid_argument("Varsta prea mica pentru angajare");
    }
}

Angajat::~Angajat(){}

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
    return 0.05 * int(get_vechime_ani() / 3 * SALARIU_BAZA);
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
    for (int i = 0; i < 3; i++)
    {
        o << data_angajare[i];
        if(i < 2)
            o << '.';
    }
    o << endl;
    o << "Domiciliu: "<< oras_domiciliu << endl;
    o << "Salariu: " << get_salariu() << " RON" << endl;
}   

ostream& operator<<(ostream &o, const Angajat& a)
{
    a.afisare(o);
    return o;
}

int Angajat::AA_CNP()   //extragem anul nasterii din CNP
{
    int an_nastere;
    if (CNP[0] == '1' || CNP[0] == '2')
        an_nastere = 1900;
    else if (CNP[0] == '5' || CNP[0] == '6')
        an_nastere = 2000;
    else
        throw invalid_argument("Varsta invalida");
    an_nastere += (CNP[1] - '0') * 10 + (CNP[2] - '0');
    return an_nastere;
}

int Angajat::LL_CNP()   //extragem luna nasterii din CNP
{
    return (CNP[3] - '0') * 10 + (CNP[4] - '0');
}

int Angajat::ZZ_CNP()   //extragem ziua nasterii din CNP
{
    return (CNP[5] - '0') * 10 + (CNP[6] - '0');
}

int Angajat::calculeaza_varsta_aprox()
{
    time_t now = time(0); 
    tm *time_now = localtime(&now); 
    int varsta = time_now->tm_year + 1900 - AA_CNP();
    if((time_now->tm_mon + 1) < LL_CNP()||
       ((time_now->tm_mon + 1) == LL_CNP() && time_now->tm_mday < ZZ_CNP()))
            varsta--; 
    return varsta;
}