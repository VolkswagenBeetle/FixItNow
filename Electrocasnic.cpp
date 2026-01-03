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

ostream& operator<<(ostream& o, const Electrocasnic& e)
{
    e.afisare(o);
    return o;
}
