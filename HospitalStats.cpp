
#include "HospitalStats.h"
#include <iostream>

using namespace std;

// ======================================================
// DISPLAY HOSPITAL STATISTICS
// ======================================================

void HospitalStats::displayStatistics(vector<Patient> patients)
{
    if (patients.empty())
    {
        cout << "\nNo patient data available.\n";
        return;
    }

    int critical = 0;
    int high = 0;
    int normal = 0;
    int moderate = 0;
    int low = 0;

    int waiting = 0;
    int treated = 0;
    int discharged = 0;

    for (size_t i = 0; i < patients.size(); i++)
    {
        int priority = patients[i].getPriority();

        switch (priority)
        {
        case 5:
            critical++;
            break;

        case 4:
            high++;
            break;

        case 3:
            normal++;
            break;

        case 2:
            moderate++;
            break;

        case 1:
            low++;
            break;
        }

        string status = patients[i].getStatus();

        if (status == "Waiting")
            waiting++;
        else if (status == "Treated")
            treated++;
        else if (status == "Discharged")
            discharged++;
    }

    cout << "\n";
    cout << "============================================================\n";
    cout << "                 HOSPITAL STATISTICS\n";
    cout << "============================================================\n";

    cout << "\nTOTAL REGISTERED PATIENTS : " << patients.size();

    cout << "\n\n--- PRIORITY DISTRIBUTION ---\n";

    cout << "Critical (5)  : " << critical << endl;
    cout << "High (4)      : " << high << endl;
    cout << "Normal (3)    : " << normal << endl;
    cout << "Moderate (2)  : " << moderate << endl;
    cout << "Low (1)       : " << low << endl;

    cout << "\n--- PATIENT STATUS ---\n";

    cout << "Waiting       : " << waiting << endl;
    cout << "Treated       : " << treated << endl;
    cout << "Discharged    : " << discharged << endl;

    cout << "\n============================================================\n";
}
