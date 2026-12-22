
#ifndef EMERGENCYQUEUE_H
#define EMERGENCYQUEUE_H

#include "Patient.h"
#include <vector>

using namespace std;

class EmergencyQueue
{
private:
    vector<Patient> heap;

    void heapifyUp(int index);
    void heapifyDown(int index);

public:
    EmergencyQueue();


    bool isEmpty();
    int size();

    void enqueue(Patient p);
    Patient dequeue();
    Patient peek();
    void removePatientByID(int id);
    bool containsPatient(int id);
    void displayQueue();
};

#endif
