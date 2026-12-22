#include <iostream>
#include <vector>
#include <string>
#include <limits>

#include "Patient.h"
#include "PatientList.h"
#include "EmergencyQueue.h"
#include "NormalQueue.h"
#include "HistoryStack.h"
#include "SearchSort.h"
#include "FileManager.h"
#include "HospitalStats.h"

using namespace std;

// ======================================================
// UTILITY FUNCTIONS
// ======================================================

void clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}


void displayMainMenu()
{
    cout << "\n\n";
    cout << "============================================================\n";
    cout << "          SMART EMERGENCY RESPONSE SYSTEM\n";
    cout << "             HOSPITAL QUEUE MANAGEMENT\n";
    cout << "============================================================\n";
    cout << "                 MAIN MENU\n";
    cout << "------------------------------------------------------------\n";

    cout << "  1.  Register New Patient\n";
    cout << "  2.  Display All Patients\n";
    cout << "  3.  Search Patient\n";
    cout << "  4.  Delete Patient Record\n";
    cout << "------------------------------------------------------------\n";
    cout << "  5.  Add Emergency Patient\n";
    cout << "  6.  View Emergency Queue\n";
    cout << "  7.  Treat Emergency Patient\n";
    cout << "------------------------------------------------------------\n";
    cout << "  8.  Add Normal Patient\n";
    cout << "  9.  View Normal Queue\n";
    cout << "  10. Treat Normal Patient\n";
    cout << "------------------------------------------------------------\n";
    cout << "  11. View Treatment History\n";
    cout << "  12. Sort Patients by Priority\n";
    cout << "  13. Discharge Patient\n";
    cout << "  14. Hospital Statistics\n";
    cout << "------------------------------------------------------------\n";
    cout << "  15. Save Patient Records\n";
    cout << "  16. Load Patient Records\n";
    cout << "------------------------------------------------------------\n";
    cout << "  0.  Exit\n";
    cout << "============================================================\n";

    cout << "Enter your choice: ";
}
// ======================================================
// MAIN FUNCTION
// ======================================================

int main()
{
    PatientList patients;
    EmergencyQueue emergencyQueue;
    NormalQueue normalQueue;
    HistoryStack history;

    const string filename = "Data/patients.txt";

    int choice;

    do
    {
        displayMainMenu();

        cin >> choice;

        if (cin.fail())
        {
            clearInput();
            cout << "\nInvalid input. Please enter a number.\n";
            continue;
        }

        // =================================================
        // 1. REGISTER NEW PATIENT
        // =================================================

        if (choice == 1)
        {
            int id;
            string name;
            int age;
            string gender;
            string disease;
            int priority;
            string doctor;

            cout << "\n--- NEW PATIENT REGISTRATION ---\n";

            cout << "Enter Patient ID: ";
            cin >> id;

            if (patients.patientExists(id))
            {
                cout << "\nPatient ID already exists.\n";
                continue;
            }

            clearInput();

            cout << "Enter Name: ";
            getline(cin, name);

            cout << "Enter Age: ";
            cin >> age;

            clearInput();

            cout << "Enter Gender: ";
            getline(cin, gender);

            cout << "Enter Disease/Complaint: ";
            getline(cin, disease);

            cout << "Enter Priority (1-5): ";
            cin >> priority;

            if (priority < 1 || priority > 5)
            {
                cout << "\nInvalid priority. Enter value between 1 and 5.\n";
                continue;
            }

            clearInput();

            cout << "Enter Doctor Name: ";
            getline(cin, doctor);

            Patient p(id, name, age, gender,
                      disease, priority, doctor);

            patients.addPatient(p);

            if (priority >= 4)
            {
                emergencyQueue.enqueue(p);

                cout << "\nPatient added to Emergency Priority Queue.";
            }
            else
            {
                normalQueue.enqueue(p);

                cout << "\nPatient added to Normal Queue.";
            }

            history.push(
                "Patient " + to_string(id) +
                " registered successfully."
            );

            cout << "\nPatient registration completed.\n";
        }

        // =================================================
        // 2. DISPLAY ALL PATIENTS
        // =================================================

        else if (choice == 2)
        {
            patients.displayAllPatients();
        }

        // =================================================
        // 3. SEARCH PATIENT
        // =================================================

        else if (choice == 3)
        {
            int id;

            cout << "\nEnter Patient ID to search: ";
            cin >> id;

            Patient* patient = patients.searchPatient(id);

            if (patient != NULL)
            {
                cout << "\nPatient Found Successfully!";
                patient->displayPatient();
            }
            else
            {
                cout << "\nPatient not found.\n";
            }
        }

        // =================================================
        // 4. DELETE PATIENT
        // =================================================

        else if (choice == 4)
{
    int id;

    cout << "\nEnter Patient ID to delete: ";
    cin >> id;

    if (!patients.patientExists(id))
    {
        cout << "\nPatient ID not found.";
    }
    else
    {
        patients.deletePatient(id);

        emergencyQueue.removePatientByID(id);
        normalQueue.removePatientByID(id);

        history.push(
            "Patient " + to_string(id) +
            " record deleted from the system."
        );

        cout << "\nPatient deleted successfully.";
        cout << "\nPatient removed from all active queues.";
    }
}

        // =================================================
        // 5. ADD EMERGENCY PATIENT
        // =================================================

        else if (choice == 5)
        {
            int id;

            cout << "\nEnter existing Patient ID: ";
            cin >> id;

            Patient* patient = patients.searchPatient(id);

            if (patient == NULL)
            {
                cout << "\nPatient not found.";
            }
            else
            {
                emergencyQueue.enqueue(*patient);

                cout << "\nPatient added to Emergency Queue.";

                history.push(
                    "Patient " + to_string(id) +
                    " added to emergency queue."
                );
            }
        }

        // =================================================
        // 6. VIEW EMERGENCY QUEUE
        // =================================================

        else if (choice == 6)
        {
            emergencyQueue.displayQueue();
        }

        // =================================================
        // 7. TREAT EMERGENCY PATIENT
        // =================================================

        else if (choice == 7)
{
    if (emergencyQueue.isEmpty())
    {
        cout << "\nEmergency queue is empty.";
    }
    else
    {
        Patient treated = emergencyQueue.dequeue();

        Patient* patient =
            patients.searchPatient(treated.getPatientID());

        if (patient != NULL)
        {
            patient->setStatus("Treated");
        }

        cout << "\nEmergency Patient Treated:";
        treated.displayPatient();

        history.push(
            "Patient " +
            to_string(treated.getPatientID()) +
            " treated as emergency case."
        );
    }
}
        // =================================================
        // 8. ADD NORMAL PATIENT
        // =================================================

        else if (choice == 8)
        {
            int id;

            cout << "\nEnter existing Patient ID: ";
            cin >> id;

            Patient* patient = patients.searchPatient(id);

            if (patient == NULL)
            {
                cout << "\nPatient not found.";
            }
            else
            {
                normalQueue.enqueue(*patient);

                cout << "\nPatient added to Normal Queue.";

                history.push(
                    "Patient " + to_string(id) +
                    " added to normal queue."
                );
            }
        }

        // =================================================
        // 9. VIEW NORMAL QUEUE
        // =================================================

        else if (choice == 9)
        {
            normalQueue.displayQueue();
        }

        // =================================================
        // 10. TREAT NORMAL PATIENT
        // =================================================

       else if (choice == 10)
{
    if (normalQueue.isEmpty())
    {
        cout << "\nNormal queue is empty.";
    }
    else
    {
        Patient treated = normalQueue.dequeue();

        Patient* patient =
            patients.searchPatient(treated.getPatientID());

        if (patient != NULL)
        {
            patient->setStatus("Treated");
        }

        cout << "\nNormal Patient Treated:";
        treated.displayPatient();

        history.push(
            "Patient " +
            to_string(treated.getPatientID()) +
            " treated from normal queue."
        );
    }
}
        // =================================================
        // 11. VIEW HISTORY
        // =================================================

        else if (choice == 11)
        {
            history.displayHistory();
        }

        // =================================================
        // 12. SORT BY PRIORITY
        // =================================================

        else if (choice == 12)
        {
            vector<Patient> patientVector =
                patients.getPatientVector();

            displaySortedPatients(patientVector);
        }
        else if (choice == 13)
{
    int id;

    cout << "\nEnter Patient ID to discharge: ";
    cin >> id;

    Patient* patient = patients.searchPatient(id);

    if (patient == NULL)
    {
        cout << "\nPatient ID not found.";
    }
    else
    {
        patient->setStatus("Discharged");

        emergencyQueue.removePatientByID(id);
        normalQueue.removePatientByID(id);

        history.push(
            "Patient " + to_string(id) +
            " discharged from hospital."
        );

        cout << "\nPatient discharged successfully.";
        cout << "\nPatient removed from active queues.";
    }
}

        // =================================================
        // 13. HOSPITAL STATISTICS
        // =================================================

        else if (choice == 14)
        {
            vector<Patient> patientVector =
                patients.getPatientVector();

            HospitalStats::displayStatistics(patientVector);
        }

        // =================================================
        // 14. SAVE RECORDS
        // =================================================

        else if (choice == 15)
        {
            vector<Patient> patientVector =
                patients.getPatientVector();

            FileManager::savePatients(
                patientVector,
                filename
            );
        }

        // =================================================
        // 15. LOAD RECORDS
        // =================================================

        else if (choice == 16)
{
    vector<Patient> loadedPatients =
        FileManager::loadPatients(filename);

    if (loadedPatients.empty())
    {
        cout << "\nNo saved patient records found.";
    }
    else
    {
        int loadedCount = 0;

        for (size_t i = 0; i < loadedPatients.size(); i++)
        {
            if (!patients.patientExists(
                    loadedPatients[i].getPatientID()))
            {
                patients.addPatient(loadedPatients[i]);
                loadedCount++;
            }
        }

        cout << "\nRecords loaded into Patient List.";
        cout << "\nNew records added: "
             << loadedCount << endl;
        cout << "Total patients now: "
             << patients.getTotalPatients() << endl;

        history.push(
            "Saved patient records loaded from file."
        );
    }
}

        // =================================================
        // 0. EXIT
        // =================================================

        else if (choice == 0)
        {
            cout << "\n============================================================\n";
            cout << "       Thank you for using Smart Hospital System!\n";
            cout << "============================================================\n";
        }

        else
        {
            cout << "\nInvalid choice. Please try again.";
        }

    }
    while (choice != 0);

    return 0;
}
