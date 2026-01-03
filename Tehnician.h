#pragma once
#include <vector>
#include "Angajat.h"

class Tehnician : public Angajat
{
    private:
        vector<string> lista_electrocasnice;
    public:
        Tehnician();
        Tehnician(string, string, string,
                int[], string);
        void adauga_lista_electrocasnice(string);
        const vector<string> &get_lista_electrocasnice() const;
        const double get_salariu() const override;
        void afisare(ostream &o) const override; 
};