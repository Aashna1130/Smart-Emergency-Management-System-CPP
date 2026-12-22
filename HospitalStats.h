
#ifndef HOSPITALSTATS_H
#define HOSPITALSTATS_H

#include "Patient.h"
#include <vector>

using namespace std;

class HospitalStats
{
public:
    static void displayStatistics(vector<Patient> patients);
};

#endif
