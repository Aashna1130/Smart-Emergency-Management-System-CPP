
#include "SearchSort.h"
#include <iostream>
#include <iomanip>

using namespace std;

// ======================================================
// LINEAR SEARCH BY PATIENT ID
// Time Complexity: O(n)
// ======================================================

Patient* linearSearchByID(vector<Patient>& patients, int id)
{
    for (size_t i = 0; i < patients.size(); i++)
    {
        if (patients[i].getPatientID() == id)
        {
            return &patients[i];
        }
    }

    return NULL;
}

// ======================================================
// BINARY SEARCH BY PATIENT ID
// Array must be sorted by ID
// Time Complexity: O(log n)
// ======================================================

int binarySearchByID(vector<Patient>& patients, int id)
{
    int low = 0;
    int high = patients.size() - 1;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        if (patients[mid].getPatientID() == id)
        {
            return mid;
        }

        if (patients[mid].getPatientID() < id)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }

    return -1;
}

// ======================================================
// MERGE FUNCTION
// ======================================================

void mergeByPriority(vector<Patient>& patients,
                     int left,
                     int mid,
                     int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<Patient> L(n1);
    vector<Patient> R(n2);

    for (int i = 0; i < n1; i++)
        L[i] = patients[left + i];

    for (int j = 0; j < n2; j++)
        R[j] = patients[mid + 1 + j];

    int i = 0;
    int j = 0;
    int k = left;

    while (i < n1 && j < n2)
    {
        if (L[i].getPriority() >= R[j].getPriority())
        {
            patients[k] = L[i];
            i++;
        }
        else
        {
            patients[k] = R[j];
            j++;
        }

        k++;
    }

    while (i < n1)
    {
        patients[k] = L[i];
        i++;
        k++;
    }

    while (j < n2)
    {
        patients[k] = R[j];
        j++;
        k++;
    }
}

// ======================================================
// MERGE SORT BY PRIORITY
// Time Complexity: O(n log n)
// ======================================================

void mergeSortByPriority(vector<Patient>& patients,
                         int left,
                         int right)
{
    if (left >= right)
        return;

    int mid = left + (right - left) / 2;

    mergeSortByPriority(patients, left, mid);
    mergeSortByPriority(patients, mid + 1, right);

    mergeByPriority(patients, left, mid, right);
}

// ======================================================
// DISPLAY SORTED PATIENTS
// ======================================================

void displaySortedPatients(vector<Patient> patients)
{
    if (patients.empty())
    {
        cout << "\nNo patient records available.\n";
        return;
    }

    mergeSortByPriority(patients, 0, patients.size() - 1);

    cout << "\n";
    cout << "============================================================\n";
    cout << "          PATIENTS SORTED BY EMERGENCY PRIORITY\n";
    cout << "============================================================\n";

    cout << left
         << setw(8) << "ID"
         << setw(20) << "Name"
         << setw(10) << "Priority"
         << setw(20) << "Disease"
         << setw(18) << "Doctor"
         << endl;

    cout << string(76, '-') << endl;

    for (size_t i = 0; i < patients.size(); i++)
    {
        cout << left
             << setw(8) << patients[i].getPatientID()
             << setw(20) << patients[i].getName()
             << setw(10) << patients[i].getPriority()
             << setw(20) << patients[i].getDisease()
             << setw(18) << patients[i].getDoctor()
             << endl;
    }

    cout << "============================================================\n";
}
