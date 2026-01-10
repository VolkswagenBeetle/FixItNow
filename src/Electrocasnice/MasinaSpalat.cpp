#include "MasinaSpalat.h"

MasinaSpalat::MasinaSpalat(string mc, string md, int a, double p, double c)
          :Electrocasnic(mc, md, a, p), capacitate(c){}

 void MasinaSpalat::afisare(ostream& o) const
{
    o << "---Masina de spalat---" << endl;
    Electrocasnic::afisare(o);
    o << "Capacitate: " << capacitate << endl;
}