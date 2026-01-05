#pragma once
#include <vector>
#include <string>
#include <sstream>
#include <fstream>

using namespace std;

inline vector<string> split(const string& s, char delim)
{
    vector<string> cuvinte;
    string cuvant;
    stringstream cuvinteStream(s);
    while(getline(cuvinteStream, cuvant, delim))
        cuvinte.push_back(cuvant);
    return cuvinte;
}