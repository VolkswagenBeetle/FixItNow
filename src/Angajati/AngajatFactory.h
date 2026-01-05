#pragma once
#include "Angajat.h"
#include "Tehnician.h"
#include "Receptioner.h"
#include "Supervizor.h"
#include <string>
#include <vector>
#include <sstream>
#include "../misc/split.h"

class AngajatFactory
{
        public:
                static Angajat* creareAngajat(const std::string& linie);
};