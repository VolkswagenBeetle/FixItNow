#pragma once
#include <ctime>
#include <string>

using namespace std;

inline string genereaza_timestamp()
{
    time_t now = time(0); //nr de secunde de la Unix Epoch
    tm *time_now = localtime(&now); //conversia
    char buffer[32];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", time_now);
    return string(buffer);
}