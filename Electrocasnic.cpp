#include "Electrocasnic.h"
#include <iostream>

using namespace std;

Electrocasnic::Electrocasnic(string mc, string md, int a, double p)
              :marca(mc), model(md), an_fabricatie(a), pret(p){}

void Electrocasnic::afisare(ostream& o) const
{
    o << "Marca: " << marca << endl;
    o << "Model: " << model << endl;
    o << "An fabricatie: " << an_fabricatie << endl;
    o << "Pret catalog: " << pret << endl;
}

int Electrocasnic::calculeaza_vechime()
{
    time_t now = time(0); //nr de secunde de la Unix Epoch
    tm *time_now = localtime(&now); //conversia
    int vechime = time_now->tm_year + 1900 - an_fabricatie;
    if (vechime <= 0)
        return 1;
    return vechime;
}

ostream& operator<<(ostream& o, const Electrocasnic& e)
{
    e.afisare(o);
    return o;
}
