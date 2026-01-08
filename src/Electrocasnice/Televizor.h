#pragma once
#include "Electrocasnic.h"
#include "iostream"

using namespace std;

class Televizor : public Electrocasnic
{
    private:
        double diagonala;
    public:
        string getTip() const override {return "Televizor";}
        Televizor(string, string, int, double, double);
        void afisare(ostream &o) const override;
        void set_diagonala(double d){diagonala = d;};
};