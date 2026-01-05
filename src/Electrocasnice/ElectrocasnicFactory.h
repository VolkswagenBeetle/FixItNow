#pragma once
#include "src/Electrocasnice/Electrocasnic.h"
#include "src/Electrocasnice/Frigider.h"
#include "src/Electrocasnice/MasinaSpalat.h"
#include "src/Electrocasnice/Televizor.h"
#include <string>
#include <vector>
#include <sstream>
#include "src/misc/split.h"

class AngajatFactory
{
    public:
        static Electrocasnic* creareElectrocasnic(const std::string& linie);
};