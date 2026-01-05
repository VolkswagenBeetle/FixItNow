#pragma once
#include "src/Electrocasnice/Electrocasnic.h"
#include "src/Electrocasnice/Frigider.h"
#include "src/Electrocasnice/MasinaSpalat.h"
#include "src/Electrocasnice/Televizor.h"
#include <string>
#include <vector>
#include <sstream>

class AngajatFactory
{
    private:
        static vector<string> split(const string& s, char delim);   //static - nu am nevoie de obiect
    public:
        static Electrocasnic* creareElectrocasnic(const std::string& linie);
};