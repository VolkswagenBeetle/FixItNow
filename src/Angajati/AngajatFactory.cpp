#include "AngajatFactory.h"

vector<string> AngajatFactory::split(const string& s, char delim)
{
    vector<string> cuvinte;
    string cuvant;
    stringstream cuvinteStream(s);
    while(getline(cuvinteStream, cuvant, delim))
        cuvinte.push_back(cuvant);
    return cuvinte;
}

Angajat* AngajatFactory::creareAngajat(const std::string& linie)
{
    vector<string> data = split(linie, ',');
    if (data.size() < 8)
        throw invalid_argument("Date insuficiente");
    int data_angajare[3];
    try
    {
        data_angajare[0] = stoi(data[4]);
        data_angajare[1] = stoi(data[5]);
        data_angajare[2] = stoi(data[6]);
    }
    catch (...) {
        throw invalid_argument("Data angajare invalida");
    }
    string oras = data[7];
    if (data[0] == "Tehnician")
    {
        return new Tehnician(data[1], data[2], data[3], data_angajare, oras);
    }
    else if (data[0] == "Receptioner")
    {
        return new Receptioner(data[1], data[2], data[3], data_angajare, oras);
    }
    else if (data[0] == "Supervizor")
    {
        return new Supervizor(data[1], data[2], data[3], data_angajare, oras);
    }
    else
    {
        throw invalid_argument("Tip angajat necunoscut: " + data[0]);
    }
}