
#include "NormalQueue.h"
#include <iostream>
#include <iomanip>

using namespace std;

// ======================================================
// QUEUE NODE CONSTRUCTOR
// ======================================================

QueueNode::QueueNode(Patient p)
{
    data = p;
    next = NULL;
}

// ======================================================
// CONSTRUCTOR
// ======================================================

NormalQueue::NormalQueue()
{
    front = NULL;
    rear = NULL;
}

// ======================================================
// DESTRUCTOR
// ======================================================

NormalQueue::~NormalQueue()
{
    while (!isEmpty())
    {
        dequeue();
    }
}

// ======================================================
// CHECK EMPTY
// ======================================================

bool NormalQueue::isEmpty()
{
    return front == NULL;
}

// ======================================================
// GET QUEUE SIZE
// ======================================================

int NormalQueue::size()
{
    int count = 0;

    QueueNode* current = front;

    while (current != NULL)
    {
        count++;
        current = current->next;
    }

    return count;
}

// ======================================================
// ENQUEUE
// FIFO INSERTION
// ======================================================

void NormalQueue::enqueue(Patient p)
{
    QueueNode* newNode = new QueueNode(p);

    // Queue is empty
    if (rear == NULL)
    {
        front = rear = newNode;
        return;
    }

    // Insert at rear
    rear->next = newNode;
    rear = newNode;
}

// ======================================================
// DEQUEUE
// FIFO DELETION
// ======================================================

Patient NormalQueue::dequeue()
{
    if (front == NULL)
    {
        return Patient();
    }

    Patient patient = front->data;

    QueueNode* temp = front;

    front = front->next;

    if (front == NULL)
    {
        rear = NULL;
    }

    delete temp;

    return patient;
}

// ======================================================
// PEEK
// ======================================================

Patient NormalQueue::peek()
{
    if (front == NULL)
    {
        return Patient();
    }

    return front->data;
}

// ======================================================
// DISPLAY NORMAL QUEUE
// ======================================================

void NormalQueue::displayQueue()
{
    if (isEmpty())
    {
        cout << "\nNormal patient queue is empty.\n";
        return;
    }

    QueueNode* current = front;

    cout << "\n";
    cout << "================================================================\n";
    cout << "                    NORMAL PATIENT QUEUE\n";
    cout << "================================================================\n";

    cout << left
         << setw(7) << "ID"
         << setw(20) << "Name"
         << setw(7) << "Age"
         << setw(20) << "Disease"
         << setw(18) << "Doctor"
         << endl;

    cout << string(72, '-') << endl;

    while (current != NULL)
    {
        cout << left
             << setw(7) << current->data.getPatientID()
             << setw(20) << current->data.getName()
             << setw(7) << current->data.getAge()
             << setw(20) << current->data.getDisease()
             << setw(18) << current->data.getDoctor()
             << endl;

        current = current->next;
    }

    cout << "================================================================\n";

    cout << "Total Patients in Normal Queue: "
         << size() << endl;

    cout << "Service Rule: FIRST IN - FIRST OUT (FIFO)\n";
}
// ======================================================
// CHECK WHETHER PATIENT EXISTS IN NORMAL QUEUE
// ======================================================

bool NormalQueue::containsPatient(int id)
{
    QueueNode* current = front;

    while (current != NULL)
    {
        if (current->data.getPatientID() == id)
        {
            return true;
        }

        current = current->next;
    }

    return false;
}

// ======================================================
// REMOVE PATIENT FROM NORMAL QUEUE
// ======================================================

void NormalQueue::removePatientByID(int id)
{
    QueueNode* current = front;
    QueueNode* previous = NULL;

    while (current != NULL)
    {
        if (current->data.getPatientID() == id)
        {
            if (previous == NULL)
            {
                front = current->next;
            }
            else
            {
                previous->next = current->next;
            }

            if (current == rear)
            {
                rear = previous;
            }

            delete current;
            return;
        }

        previous = current;
        current = current->next;
    }
}
