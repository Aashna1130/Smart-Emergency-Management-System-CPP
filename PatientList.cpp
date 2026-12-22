
#include "PatientList.h"
#include <iostream>
#include <iomanip>

using namespace std;

// ======================================================
// PATIENT NODE CONSTRUCTOR
// ======================================================

PatientNode::PatientNode(Patient p)
{
    data = p;
    next = NULL;
}

// ======================================================
// PATIENT LIST CONSTRUCTOR
// ======================================================

PatientList::PatientList()
{
    head = NULL;
}

// ======================================================
// DESTRUCTOR
// ======================================================

PatientList::~PatientList()
{
    PatientNode* current = head;

    while (current != NULL)
    {
        PatientNode* temp = current;
        current = current->next;
        delete temp;
    }

    head = NULL;
}

// ======================================================
// CHECK WHETHER PATIENT ID EXISTS
// ======================================================

bool PatientList::patientExists(int id)
{
    PatientNode* current = head;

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
// ADD PATIENT
// ======================================================

void PatientList::addPatient(Patient p)
{
    PatientNode* newNode = new PatientNode(p);

    // If list is empty
    if (head == NULL)
    {
        head = newNode;
        return;
    }

    // Traverse to last node
    PatientNode* current = head;

    while (current->next != NULL)
    {
        current = current->next;
    }

    current->next = newNode;
}

// ======================================================
// DELETE PATIENT
// ======================================================

bool PatientList::deletePatient(int id)
{
    if (head == NULL)
    {
        return false;
    }

    // If first node contains the patient
    if (head->data.getPatientID() == id)
    {
        PatientNode* temp = head;
        head = head->next;

        delete temp;

        return true;
    }

    PatientNode* current = head;

    while (current->next != NULL)
    {
        if (current->next->data.getPatientID() == id)
        {
            PatientNode* temp = current->next;

            current->next = temp->next;

            delete temp;

            return true;
        }

        current = current->next;
    }

    return false;
}

// ======================================================
// SEARCH PATIENT BY ID
// ======================================================

Patient* PatientList::searchPatient(int id)
{
    PatientNode* current = head;

    while (current != NULL)
    {
        if (current->data.getPatientID() == id)
        {
            return &(current->data);
        }

        current = current->next;
    }

    return NULL;
}

// ======================================================
// DISPLAY ALL PATIENTS
// ======================================================

void PatientList::displayAllPatients()
{
    if (head == NULL)
    {
        cout << "\nNo patient records available.\n";
        return;
    }

    cout << "\n";
    cout << "================================================================================\n";
    cout << "                         ALL PATIENT RECORDS\n";
    cout << "================================================================================\n";

    cout << left
         << setw(7) << "ID"
         << setw(20) << "Name"
         << setw(7) << "Age"
         << setw(12) << "Gender"
         << setw(20) << "Disease"
         << setw(10) << "Priority"
         << setw(15) << "Status"
         << endl;

    cout << string(91, '-') << endl;

    PatientNode* current = head;

    while (current != NULL)
    {
        Patient p = current->data;

        cout << left
             << setw(7) << p.getPatientID()
             << setw(20) << p.getName()
             << setw(7) << p.getAge()
             << setw(12) << p.getGender()
             << setw(20) << p.getDisease()
             << setw(10) << p.getPriority()
             << setw(15) << p.getStatus()
             << endl;

        current = current->next;
    }

    cout << "================================================================================\n";
}

// ======================================================
// COUNT TOTAL PATIENTS
// ======================================================

int PatientList::getTotalPatients()
{
    int count = 0;

    PatientNode* current = head;

    while (current != NULL)
    {
        count++;
        current = current->next;
    }

    return count;
}

// ======================================================
// CONVERT LINKED LIST TO VECTOR
// ======================================================

vector<Patient> PatientList::getPatientVector()
{
    vector<Patient> patients;

    PatientNode* current = head;

    while (current != NULL)
    {
        patients.push_back(current->data);
        current = current->next;
    }

    return patients;
}
