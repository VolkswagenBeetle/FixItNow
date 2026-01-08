#pragma once
#include <vector>
#include "Angajat.h"

class Tehnician : public Angajat
{
    private:
        int cereri_active;
        int bonus;
        vector<string> lista_electrocasnice;
        vector<int> id_cereri_active;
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
        void adauga_cerere_activa(int);
        void scoate_cerere_activa(int);
        void adauga_bonus(int b);
        vector<int> get_id_cereri_active(){return id_cereri_active;};
};
//de adaugat cererile la salariu