#pragma once
#include "Angajat.h"
#include "Tehnician.h"
#include "Receptioner.h"
#include "Supervizor.h"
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