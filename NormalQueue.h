
#ifndef NORMALQUEUE_H
#define NORMALQUEUE_H

#include "Patient.h"

using namespace std;

class QueueNode
{
public:
    Patient data;
    QueueNode* next;

    QueueNode(Patient p);
};

class NormalQueue
{
private:
    QueueNode* front;
    QueueNode* rear;

public:
    NormalQueue();
    ~NormalQueue();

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
