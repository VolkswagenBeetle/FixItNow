#pragma once
#include <string>

using namespace std;

class Electrocasnic
{
    protected:
        string marca;
        string model;
        int an_fabricatie;
        double pret;
    public:
        void set_pret(double p){pret = p;};
        virtual string getTip() const = 0;
        Electrocasnic(string, string, int, double);
        virtual ~Electrocasnic() = default;
        double getPret() const {return pret;}
        int getAn() const {return an_fabricatie;}
        string getMarca() const {return marca;}
        string getModel() const {return model;}
        virtual void afisare(ostream &o) const;
        int calculeaza_vechime();
        friend ostream& operator<<(ostream& o, const Electrocasnic& e);
};