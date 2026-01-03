#include "Frigider.h"

Frigider::Frigider(string mc, string md, int a, double p, bool c) 
         :Electrocasnic(mc, md, a, p), congelator(c){}

void Frigider::afisare(ostream& o) const
{
    o << "-----Frigider-----" << endl;
    Electrocasnic::afisare(o);
    o << "Frigiderul ";
    if (congelator)
        o << "are ";
    else
        o << "nu are ";
    o << "congelator" << endl;
}