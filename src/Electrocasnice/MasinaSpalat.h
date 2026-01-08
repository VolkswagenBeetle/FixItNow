#pragma once
#include "Electrocasnic.h"
#include <iostream>

using namespace std;

class MasinaSpalat : public Electrocasnic
{
    private:
        double capacitate;
    public:
        string getTip() const override {return "MasinaSpalat";}
        MasinaSpalat(string, string, int, double, double);
        void afisare(ostream& o) const override;
        void set_capacitate(double c){capacitate = c;};
};