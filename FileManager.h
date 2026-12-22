
#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "Patient.h"
#include <vector>
#include <string>

using namespace std;

class FileManager
{
public:
    static void savePatients(vector<Patient> patients, string filename);
    static vector<Patient> loadPatients(string filename);
};

#endif
