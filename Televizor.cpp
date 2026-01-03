#include "Televizor.h"

Televizor::Televizor(string mc, string md, int a, double p, double d)
          :Electrocasnic(mc, md, a, p), diagonala(d){}

 void Televizor::afisare(ostream& o) const
{
    o << "-----Televizor-----" << endl;
    Electrocasnic::afisare(o);
    o << "Diagonala: " << diagonala << endl;
}