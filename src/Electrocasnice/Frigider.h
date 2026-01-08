#pragma once
#include "Electrocasnic.h"
#include <iostream>

using namespace std;

class Frigider : public Electrocasnic
{
    private:
        bool congelator = false;
    public:
        string getTip() const override {return "Frigider";}
        Frigider(string, string, int, double, bool);
        void afisare(ostream& o) const override;
        void set_congelator(bool c){congelator = c;};
};