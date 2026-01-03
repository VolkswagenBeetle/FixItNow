#pragma once
#include <string>
#include <iostream>

using namespace std;

class Angajat
{
    private:
        static int current_ID;

    protected:
        const int ID;
        string nume;
        string prenume;
        string CNP;
        int data_angajare[3]{};
        string oras_domiciliu;
        const int SALARIU_BAZA = 4000;

    public:
        void set_nume(string);
        void set_data_angajare(int[]);
        bool CNP_valid(const string& c);
        Angajat();
        Angajat(string, string, string,
                int[], string );
        virtual ~Angajat();
        Angajat(const Angajat&) = delete;
        Angajat& operator=(const Angajat&) = delete; // evitam copieri incorecta
        int get_vechime_ani() const;
        const double get_bonusFidelitate() const;
        virtual const double get_salariu() const;
        virtual void afisare(ostream &o) const;
        friend ostream& operator<<(ostream &o, const Angajat& a);
};