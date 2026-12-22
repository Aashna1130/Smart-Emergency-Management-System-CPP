
#include "Patient.h"
#include <iostream>
#include <iomanip>

using namespace std;

// Default Constructor
Patient::Patient()
{
    patientID = 0;
    name = "";
    age = 0;
    gender = "";
    disease = "";
    priority = 0;
    doctor = "";
    status = "Waiting";
}

// Parameterized Constructor
Patient::Patient(int id, string n, int a, string g,
                 string d, int p, string doc)
{
    patientID = id;
    name = n;
    age = a;
    gender = g;
    disease = d;
    priority = p;
    doctor = doc;
    status = "Waiting";
}

// Setters
void Patient::setPatientID(int id)
{
    patientID = id;
}

void Patient::setName(string n)
{
    name = n;
}

void Patient::setAge(int a)
{
    age = a;
}

void Patient::setGender(string g)
{
    gender = g;
}

void Patient::setDisease(string d)
{
    disease = d;
}

void Patient::setPriority(int p)
{
    priority = p;
}

void Patient::setDoctor(string doc)
{
    doctor = doc;
}

void Patient::setStatus(string s)
{
    status = s;
}

// Getters
int Patient::getPatientID()
{
    return patientID;
}

string Patient::getName()
{
    return name;
}

int Patient::getAge()
{
    return age;
}

string Patient::getGender()
{
    return gender;
}

string Patient::getDisease()
{
    return disease;
}

int Patient::getPriority() const
{
    return priority;
}

string Patient::getDoctor()
{
    return doctor;
}

string Patient::getStatus()
{
    return status;
}

// Display patient information
void Patient::displayPatient()
{
    cout << "\n----------------------------------------" << endl;
    cout << "Patient ID : " << patientID << endl;
    cout << "Name       : " << name << endl;
    cout << "Age        : " << age << endl;
    cout << "Gender     : " << gender << endl;
    cout << "Disease    : " << disease << endl;
    cout << "Priority   : " << priority << endl;
    cout << "Doctor     : " << doctor << endl;
    cout << "Status     : " << status << endl;
    cout << "----------------------------------------" << endl;
}
