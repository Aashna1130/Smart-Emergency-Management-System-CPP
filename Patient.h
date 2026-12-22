
#ifndef PATIENT_H
#define PATIENT_H

#include <string>
using namespace std;

class Patient
{
private:
    int patientID;
    string name;
    int age;
    string gender;
    string disease;
    int priority;
    string doctor;
    string status;

public:

    // Default Constructor
    Patient();

    // Parameterized Constructor
    Patient(int id, string n, int a, string g,
            string d, int p, string doc);

    // Setters
    void setPatientID(int id);
    void setName(string n);
    void setAge(int a);
    void setGender(string g);
    void setDisease(string d);
    void setPriority(int p);
    void setDoctor(string doc);
    void setStatus(string s);

    // Getters
    int getPatientID();
    string getName();
    int getAge();
    string getGender();
    string getDisease();
    int getPriority() const;
    string getDoctor();
    string getStatus();

    // Display patient information
    void displayPatient();
};

#endif
