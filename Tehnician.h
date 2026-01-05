#pragma once
#include <vector>
#include "Angajat.h"

class Tehnician : public Angajat
{
    private:
        int cereri_active;
        int bonus;
        vector<string> lista_electrocasnice;
    public:
        Tehnician();
        Tehnician(string, string, string,
                int[], string);
        void adauga_lista_electrocasnice(string);
        const vector<string> &get_lista_electrocasnice() const;
        const double get_salariu() const override;
        void afisare(ostream &o) const override; 
        string getTip() const override{return "Tehnician";};
        int get_nr_cereri(){return cereri_active;};
        void adauga_cerere(){cereri_active++;};
        void scoate_cerere(){cereri_active--;};
        void adauga_bonus(int b);
};
//de adaugat cererile la salariu