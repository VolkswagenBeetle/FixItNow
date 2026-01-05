#pragma once
#include "src/Angajati/Angajat.h"
#include "src/Angajati/Tehnician.h"
#include "src/Angajati/Receptioner.h"
#include "src/Angajati/Supervizor.h"
#include <string>
#include <vector>
#include <sstream>

class AngajatFactory
{
    private:
        static vector<string> split(const string& s, char delim);   //static - nu am nevoie de obiect
    public:
        static Angajat* creareAngajat(const std::string& linie);
};