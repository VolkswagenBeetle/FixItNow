#pragma once
#include "Electrocasnic.h"
#include "Frigider.h"
#include "MasinaSpalat.h"
#include "Televizor.h"
#include <string>
#include <vector>
#include <sstream>
#include "../misc/split.h"

class ElectrocasnicFactory
{
    public:
        static Electrocasnic* creareElectrocasnic(const std::string& linie);
};