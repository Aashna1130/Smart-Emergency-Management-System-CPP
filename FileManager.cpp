#include "FileManager.h"
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

// ======================================================
// SAVE PATIENT RECORDS
// ======================================================

void FileManager::savePatients(vector<Patient> patients, string filename)
{
    ofstream file(filename.c_str());

    if (!file)
    {
        cout << "\nError: Unable to open file for saving.\n";
        return;
    }

    for (size_t i = 0; i < patients.size(); i++)
    {
        file << patients[i].getPatientID() << "|"
             << patients[i].getName() << "|"
             << patients[i].getAge() << "|"
             << patients[i].getGender() << "|"
             << patients[i].getDisease() << "|"
             << patients[i].getPriority() << "|"
             << patients[i].getDoctor() << "|"
             << patients[i].getStatus()
             << endl;
    }

    file.close();

    cout << "\nPatient records saved successfully.\n";
}

// ======================================================
// LOAD PATIENT RECORDS
// ======================================================

vector<Patient> FileManager::loadPatients(string filename)
{
    vector<Patient> patients;

    ifstream file(filename.c_str());

    if (!file)
    {
        cout << "\nNo saved patient file found.\n";
        return patients;
    }

    string line;

    while (getline(file, line))
    {
        if (line.empty())
            continue;

        stringstream ss(line);

        string idStr;
        string name;
        string ageStr;
        string gender;
        string disease;
        string priorityStr;
        string doctor;
        string status;

        getline(ss, idStr, '|');
        getline(ss, name, '|');
        getline(ss, ageStr, '|');
        getline(ss, gender, '|');
        getline(ss, disease, '|');
        getline(ss, priorityStr, '|');
        getline(ss, doctor, '|');
        getline(ss, status, '|');

        int id = stoi(idStr);
        int age = stoi(ageStr);
        int priority = stoi(priorityStr);

        Patient p(
            id,
            name,
            age,
            gender,
            disease,
            priority,
            doctor
        );

        p.setStatus(status);

        patients.push_back(p);
    }

    file.close();

    cout << "\nPatient records loaded successfully.\n";

    return patients;
}
