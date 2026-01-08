#pragma once
#include <string>
#include <iostream>
#include <stdexcept>

using namespace std;

class Angajat
{
    private:
        static int current_ID;
        int AA_CNP();
        int LL_CNP();
        int ZZ_CNP();
        int calculeaza_varsta_aprox();

    protected:
        const int ID;
        string nume;
        string prenume;
        string CNP;
        int data_angajare[3]{};
        string oras_domiciliu;
        const int SALARIU_BAZA = 4000;

    public:
        int get_ID(){return ID;};
        string get_nume(){return nume;};
        string get_prenume(){return prenume;};
        string get_CNP(){return CNP;};
        void set_nume(string n){nume = n;};
        void set_prenume(string p){prenume = p;};
        void set_oras(string o){oras_domiciliu = o;};
        void set_data_angajare(int[]);
        bool CNP_valid(const string& c);
        Angajat();
        Angajat(string, string, string,
                int[], string );
        virtual ~Angajat();
        Angajat(const Angajat&) = delete;
        Angajat& operator=(const Angajat&) = delete;
        int get_vechime_ani() const;
        const double get_bonusFidelitate() const;
        virtual const double get_salariu() const;
        virtual void afisare(ostream &o) const;
        friend ostream& operator<<(ostream &o, const Angajat& a);
        virtual string getTip() const = 0;
};