#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <thread>
#include <chrono>

#include "src/Service/Service.h"
#include "src/Electrocasnice/ElectrocasnicFactory.h"

using namespace std;

int main() {
    Service* service = Service::getService();
    service->meniu();
    return 0;
}