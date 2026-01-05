#include "ElectrocasnicFactory.h"

Electrocasnic* ElectrocasnicFactory::creareElectrocasnic(const std::string& linie)
{
    vector<string> data = split(linie, ',');
    if (data.size() < 6)
        throw invalid_argument("Date insuficiente");
    if (data[0] == "Frigider")
    {
        bool are_congelator = (stoi(data[5]) == 1);
        return new Frigider(data[1], data[2], stoi(data[3]), stod(data[4]), are_congelator);
    }
    else if (data[0] == "MasinaSpalat")
    {
        double capacitate = stod(data[5]);
        return new MasinaSpalat(data[1], data[2], stoi(data[3]), stod(data[4]), capacitate);
    }
    else if (data[0] == "Televizor")
    {
        double diagonala = stod(data[5]);
        return new Televizor(data[1], data[2], stoi(data[3]), stod(data[4]), diagonala);
    }
    else
    {
        throw invalid_argument("Tip electrocasnic necunoscut: " + data[0]);
    }
}