#include "Supervizor.h"

Supervizor::Supervizor() : Angajat(){}

Supervizor::Supervizor(string n, string p, string c,
                int d[], string o)
          : Angajat(n, p, c, d, o){}

const double Supervizor::get_salariu() const 
{
      double sum = Angajat::get_salariu();
      sum += 0.2 * SALARIU_BAZA;
      return sum;
}

void Supervizor::afisare(ostream &o) const
{
    o << getTip() << endl;  
    Angajat::afisare(o);
    o << endl << endl;
}