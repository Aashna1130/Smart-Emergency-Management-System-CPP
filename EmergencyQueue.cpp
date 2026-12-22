
#include "EmergencyQueue.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

using namespace std;

// ======================================================
// CONSTRUCTOR
// ======================================================

EmergencyQueue::EmergencyQueue()
{
    heap.clear();
}

// ======================================================
// CHECK EMPTY
// ======================================================

bool EmergencyQueue::isEmpty()
{
    return heap.empty();
}

// ======================================================
// GET QUEUE SIZE
// ======================================================

int EmergencyQueue::size()
{
    return heap.size();
}

// ======================================================
// HEAPIFY UP
// Used after insertion
// ======================================================

void EmergencyQueue::heapifyUp(int index)
{
    while (index > 0)
    {
        int parent = (index - 1) / 2;

        // Max Heap:
        // Parent should have greater priority
        if (heap[parent].getPriority() >=
            heap[index].getPriority())
        {
            break;
        }

        swap(heap[parent], heap[index]);

        index = parent;
    }
}

// ======================================================
// HEAPIFY DOWN
// Used after deletion
// ======================================================

void EmergencyQueue::heapifyDown(int index)
{
    int n = heap.size();

    while (true)
    {
        int largest = index;

        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < n &&
            heap[left].getPriority() >
            heap[largest].getPriority())
        {
            largest = left;
        }

        if (right < n &&
            heap[right].getPriority() >
            heap[largest].getPriority())
        {
            largest = right;
        }

        if (largest == index)
        {
            break;
        }

        swap(heap[index], heap[largest]);

        index = largest;
    }
}

// ======================================================
// ENQUEUE
// ======================================================

void EmergencyQueue::enqueue(Patient p)
{
    heap.push_back(p);

    heapifyUp(heap.size() - 1);
}

// ======================================================
// DEQUEUE
// Removes highest priority patient
// ======================================================

Patient EmergencyQueue::dequeue()
{
    if (heap.empty())
    {
        return Patient();
    }

    Patient highestPriorityPatient = heap[0];

    heap[0] = heap.back();

    heap.pop_back();

    if (!heap.empty())
    {
        heapifyDown(0);
    }

    return highestPriorityPatient;
}

// ======================================================
// PEEK
// Shows highest priority patient
// ======================================================

Patient EmergencyQueue::peek()
{
    if (heap.empty())
    {
        return Patient();
    }

    return heap[0];
}

// ======================================================
// GET PRIORITY NAME
// ======================================================

string getPriorityName(int priority)
{
    switch (priority)
    {
    case 5:
        return "CRITICAL";

    case 4:
        return "HIGH";

    case 3:
        return "NORMAL";

    case 2:
        return "MODERATE";

    case 1:
        return "LOW";

    default:
        return "UNKNOWN";
    }
}

// ======================================================
// DISPLAY EMERGENCY QUEUE
// ======================================================

void EmergencyQueue::displayQueue()
{
    if (heap.empty())
    {
        cout << "\nEmergency queue is empty.\n";
        return;
    }

    vector<Patient> displayList = heap;

    sort(displayList.begin(),
         displayList.end(),
         [](const Patient& a, const Patient& b)
         {
             return a.getPriority() > b.getPriority();
         });

    cout << "\n";
    cout << "====================================================================\n";
    cout << "                    EMERGENCY PRIORITY QUEUE\n";
    cout << "====================================================================\n";

    cout << left
         << setw(7) << "ID"
         << setw(20) << "Name"
         << setw(15) << "Priority"
         << setw(20) << "Disease"
         << setw(18) << "Doctor"
         << endl;

    cout << string(80, '-') << endl;

    for (size_t i = 0; i < displayList.size(); i++)
    {
        cout << left
             << setw(7)
             << displayList[i].getPatientID()

             << setw(20)
             << displayList[i].getName()

             << setw(15)
             << getPriorityName(
                    displayList[i].getPriority())

             << setw(20)
             << displayList[i].getDisease()

             << setw(18)
             << displayList[i].getDoctor()

             << endl;
    }

    cout << "====================================================================\n";

    cout << "Total Emergency Patients: "
         << heap.size() << endl;

    cout << "Highest Priority: "
         << getPriorityName(heap[0].getPriority())
         << endl;
}
// ======================================================
// CHECK WHETHER PATIENT EXISTS IN EMERGENCY QUEUE
// ======================================================

bool EmergencyQueue::containsPatient(int id)
{
    for (size_t i = 0; i < heap.size(); i++)
    {
        if (heap[i].getPatientID() == id)
        {
            return true;
        }
    }

    return false;
}

// ======================================================
// REMOVE PATIENT FROM EMERGENCY QUEUE
// ======================================================

void EmergencyQueue::removePatientByID(int id)
{
    for (size_t i = 0; i < heap.size(); i++)
    {
        if (heap[i].getPatientID() == id)
        {
            heap[i] = heap.back();
            heap.pop_back();

            if (i < heap.size())
            {
                heapifyDown(i);
                heapifyUp(i);
            }

            return;
        }
    }
}
