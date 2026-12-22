
#ifndef PATIENTLIST_H
#define PATIENTLIST_H

#include "Patient.h"
#include <vector>

using namespace std;

// Node of Singly Linked List
class PatientNode
{
public:
    Patient data;
    PatientNode* next;

    PatientNode(Patient p);
};

class PatientList
{
private:
    PatientNode* head;

public:
    PatientList();
    ~PatientList();

    void addPatient(Patient p);
    bool deletePatient(int id);
    Patient* searchPatient(int id);

    void displayAllPatients();
    int getTotalPatients();

    vector<Patient> getPatientVector();
    bool patientExists(int id);
};

#endif
