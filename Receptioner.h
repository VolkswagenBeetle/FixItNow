#pragma once
#include "Angajat.h"
#include <vector>

class Receptioner : public Angajat
{
    private:
        vector<int> lista_ID;
    public:
        void adauga_lista_ID(int ID);
        const vector<int> &get_lista_ID() const;
        Receptioner();
        Receptioner(string , string , string , int[], string);
        const double get_salariu() const override;
        void afisare(ostream &o) const override;
        string getTip() const override{return "Receptioner";};
};