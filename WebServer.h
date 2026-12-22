#ifndef WEBSERVER_H
#define WEBSERVER_H

#include "Patient.h"
#include "PatientList.h"
#include "EmergencyQueue.h"
#include "NormalQueue.h"
#include "HistoryStack.h"
#include "FileManager.h"
#include <string>

using namespace std;

class WebServer
{
private:
    PatientList* patients;
    EmergencyQueue* emergencyQueue;
    NormalQueue* normalQueue;
    HistoryStack* history;
    string filename;

    string urlDecode(string value);
    string getParam(string data, string key);
    string jsonEscape(string value);

    string patientToJSON(Patient p);
    string patientsJSON();
    string emergencyJSON();
    string normalJSON();
    string historyJSON();
    string statsJSON();

    string handleRequest(string method, string path, string body);

    void sendResponse(int client, string content,
                      string contentType = "application/json");

    void serveFile(int client, string path);

public:
    WebServer(PatientList* p,
              EmergencyQueue* eq,
              NormalQueue* nq,
              HistoryStack* h);

    void start(int port);
};

#endif
