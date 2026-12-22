#include "WebServer.h"
#include "FileManager.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <cstring>
#include <cstdlib>

#include <winsock2.h>
#include <windows.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;


// ============================================================
// CONSTRUCTOR
// ============================================================

WebServer::WebServer(PatientList* p,
                     EmergencyQueue* eq,
                     NormalQueue* nq,
                     HistoryStack* h)
{
    patients = p;
    emergencyQueue = eq;
    normalQueue = nq;
    history = h;

    filename = "Data/patients.txt";
}


// ============================================================
// URL DECODE
// ============================================================

string WebServer::urlDecode(string value)
{
    string result;

    for (size_t i = 0; i < value.length(); i++)
    {
        if (value[i] == '+')
        {
            result += ' ';
        }
        else if (value[i] == '%' &&
                 i + 2 < value.length())
        {
            string hex =
                value.substr(i + 1, 2);

            char ch =
                (char)strtol(
                    hex.c_str(),
                    NULL,
                    16
                );

            result += ch;

            i += 2;
        }
        else
        {
            result += value[i];
        }
    }

    return result;
}


// ============================================================
// GET PARAMETER
// ============================================================

string WebServer::getParam(string data,
                            string key)
{
    string search =
        key + "=";

    size_t start =
        data.find(search);

    if (start == string::npos)
    {
        return "";
    }

    start += search.length();

    size_t end =
        data.find("&", start);

    if (end == string::npos)
    {
        end = data.length();
    }

    return urlDecode(
        data.substr(
            start,
            end - start
        )
    );
}


// ============================================================
// JSON ESCAPE
// ============================================================

string WebServer::jsonEscape(string value)
{
    string result;

    for (size_t i = 0;
         i < value.length();
         i++)
    {
        if (value[i] == '"')
        {
            result += "\\\"";
        }
        else if (value[i] == '\\')
        {
            result += "\\\\";
        }
        else if (value[i] == '\n')
        {
            result += "\\n";
        }
        else
        {
            result += value[i];
        }
    }

    return result;
}


// ============================================================
// PATIENT TO JSON
// ============================================================

string WebServer::patientToJSON(Patient p)
{
    stringstream ss;

    ss << "{";

    ss << "\"id\":"
       << p.getPatientID()
       << ",";

    ss << "\"name\":\""
       << jsonEscape(p.getName())
       << "\",";

    ss << "\"age\":"
       << p.getAge()
       << ",";

    ss << "\"gender\":\""
       << jsonEscape(p.getGender())
       << "\",";

    ss << "\"disease\":\""
       << jsonEscape(p.getDisease())
       << "\",";

    ss << "\"priority\":"
       << p.getPriority()
       << ",";

    ss << "\"doctor\":\""
       << jsonEscape(p.getDoctor())
       << "\",";

    ss << "\"status\":\""
       << jsonEscape(p.getStatus())
       << "\"";

    ss << "}";

    return ss.str();
}


// ============================================================
// ALL PATIENTS JSON
// ============================================================

string WebServer::patientsJSON()
{
    vector<Patient> list =
        patients->getPatientVector();

    string result = "[";

    for (size_t i = 0;
         i < list.size();
         i++)
    {
        if (i > 0)
        {
            result += ",";
        }

        result +=
            patientToJSON(list[i]);
    }

    result += "]";

    return result;
}


// ============================================================
// EMERGENCY QUEUE JSON
// ============================================================

string WebServer::emergencyJSON()
{
    vector<Patient> list =
        patients->getPatientVector();

    vector<Patient> emergency;

    for (size_t i = 0;
         i < list.size();
         i++)
    {
        if (list[i].getPriority() >= 4 &&
            list[i].getStatus() == "Waiting")
        {
            emergency.push_back(
                list[i]
            );
        }
    }

    sort(
        emergency.begin(),
        emergency.end(),
        [](const Patient& a,
           const Patient& b)
        {
            return a.getPriority() >
                   b.getPriority();
        }
    );

    string result = "[";

    for (size_t i = 0;
         i < emergency.size();
         i++)
    {
        if (i > 0)
        {
            result += ",";
        }

        result +=
            patientToJSON(
                emergency[i]
            );
    }

    result += "]";

    return result;
}


// ============================================================
// NORMAL QUEUE JSON
// ============================================================

string WebServer::normalJSON()
{
    vector<Patient> list =
        patients->getPatientVector();

    string result = "[";

    bool first = true;

    for (size_t i = 0;
         i < list.size();
         i++)
    {
        if (list[i].getPriority() < 4 &&
            list[i].getStatus() == "Waiting")
        {
            if (!first)
            {
                result += ",";
            }

            result +=
                patientToJSON(
                    list[i]
                );

            first = false;
        }
    }

    result += "]";

    return result;
}


// ============================================================
// HISTORY JSON
// ============================================================

string WebServer::historyJSON()
{
    string result = "[";

    string current =
        history->peek();

    if (current != "")
    {
        result += "\"";

        result +=
            jsonEscape(current);

        result += "\"";
    }

    result += "]";

    return result;
}


// ============================================================
// STATISTICS JSON
// ============================================================

string WebServer::statsJSON()
{
    vector<Patient> list =
        patients->getPatientVector();

    int emergency = 0;
    int normal = 0;
    int treated = 0;
    int discharged = 0;
    int critical = 0;

    for (size_t i = 0;
         i < list.size();
         i++)
    {
        if (list[i].getStatus() ==
            "Waiting")
        {
            if (list[i].getPriority() >= 4)
            {
                emergency++;
            }
            else
            {
                normal++;
            }
        }

        if (list[i].getStatus() ==
            "Treated")
        {
            treated++;
        }

        if (list[i].getStatus() ==
            "Discharged")
        {
            discharged++;
        }

        if (list[i].getPriority() == 5 &&
            list[i].getStatus() ==
            "Waiting")
        {
            critical++;
        }
    }

    stringstream ss;

    ss << "{";

    ss << "\"total\":"
       << list.size()
       << ",";

    ss << "\"emergency\":"
       << emergency
       << ",";

    ss << "\"normal\":"
       << normal
       << ",";

    ss << "\"treated\":"
       << treated
       << ",";

    ss << "\"discharged\":"
       << discharged
       << ",";

    ss << "\"critical\":"
       << critical;

    ss << "}";

    return ss.str();
}


// ============================================================
// HANDLE API REQUEST
// ============================================================

string WebServer::handleRequest(
    string method,
    string path,
    string body)
{

    // ========================================================
    // REGISTER PATIENT
    // ========================================================

    if (method == "POST" &&
        path == "/api/register")
    {
        int id =
            atoi(
                getParam(
                    body,
                    "id"
                ).c_str()
            );

        string name =
            getParam(
                body,
                "name"
            );

        int age =
            atoi(
                getParam(
                    body,
                    "age"
                ).c_str()
            );

        string gender =
            getParam(
                body,
                "gender"
            );

        string disease =
            getParam(
                body,
                "disease"
            );

        int priority =
            atoi(
                getParam(
                    body,
                    "priority"
                ).c_str()
            );

        string doctor =
            getParam(
                body,
                "doctor"
            );


        // ----------------------------------------------------
        // DUPLICATE ID CHECK
        // ----------------------------------------------------

        if (patients->patientExists(id))
        {
            return
                "{\"success\":false,"
                "\"message\":"
                "\"Patient ID already exists\"}";
        }


        // ----------------------------------------------------
        // CREATE PATIENT
        // ----------------------------------------------------

        Patient p(
            id,
            name,
            age,
            gender,
            disease,
            priority,
            doctor
        );


        // ----------------------------------------------------
        // ADD TO LINKED LIST
        // ----------------------------------------------------

        patients->addPatient(p);


        // ----------------------------------------------------
        // ADD TO APPROPRIATE QUEUE
        // ----------------------------------------------------

        if (priority >= 4)
        {
            emergencyQueue->enqueue(p);
        }
        else
        {
            normalQueue->enqueue(p);
        }


        // ----------------------------------------------------
        // ADD OPERATION TO STACK
        // ----------------------------------------------------

        history->push(
            "Patient " +
            to_string(id) +
            " registered successfully."
        );


        // ----------------------------------------------------
        // SAVE DATA
        // ----------------------------------------------------

        FileManager::savePatients(
            patients->getPatientVector(),
            filename
        );


        return
            "{\"success\":true,"
            "\"message\":"
            "\"Patient registered successfully\"}";
    }


    // ========================================================
    // ALL PATIENTS
    // ========================================================

    if (method == "GET" &&
        path == "/api/patients")
    {
        return patientsJSON();
    }


    // ========================================================
    // EMERGENCY QUEUE
    // ========================================================

    if (method == "GET" &&
        path == "/api/emergency")
    {
        return emergencyJSON();
    }


    // ========================================================
    // NORMAL QUEUE
    // ========================================================

    if (method == "GET" &&
        path == "/api/normal")
    {
        return normalJSON();
    }


    // ========================================================
    // STATISTICS
    // ========================================================

    if (method == "GET" &&
        path == "/api/stats")
    {
        return statsJSON();
    }


    // ========================================================
    // TREAT EMERGENCY
    // ========================================================

    if (method == "POST" &&
        path == "/api/treat-emergency")
    {
        if (emergencyQueue->isEmpty())
        {
            return
                "{\"success\":false,"
                "\"message\":"
                "\"No emergency patients waiting\"}";
        }


        Patient treated =
            emergencyQueue->dequeue();


        Patient* patient =
            patients->searchPatient(
                treated.getPatientID()
            );


        if (patient != NULL)
        {
            patient->setStatus(
                "Treated"
            );
        }


        history->push(
            "Patient " +
            to_string(
                treated.getPatientID()
            ) +
            " treated as emergency case."
        );


        // ----------------------------------------------------
        // SAVE UPDATED DATA
        // ----------------------------------------------------

        FileManager::savePatients(
            patients->getPatientVector(),
            filename
        );


        return
            "{\"success\":true,"
            "\"message\":"
            "\"Emergency patient treated\"}";
    }


    // ========================================================
    // TREAT NORMAL
    // ========================================================

    if (method == "POST" &&
        path == "/api/treat-normal")
    {
        if (normalQueue->isEmpty())
        {
            return
                "{\"success\":false,"
                "\"message\":"
                "\"No normal patients waiting\"}";
        }


        Patient treated =
            normalQueue->dequeue();


        Patient* patient =
            patients->searchPatient(
                treated.getPatientID()
            );


        if (patient != NULL)
        {
            patient->setStatus(
                "Treated"
            );
        }


        history->push(
            "Patient " +
            to_string(
                treated.getPatientID()
            ) +
            " treated from normal queue."
        );


        // ----------------------------------------------------
        // SAVE UPDATED DATA
        // ----------------------------------------------------

        FileManager::savePatients(
            patients->getPatientVector(),
            filename
        );


        return
            "{\"success\":true,"
            "\"message\":"
            "\"Normal patient treated\"}";
    }


    // ========================================================
    // SEARCH PATIENT
    // ========================================================

    if (method == "GET" &&
        path.find("/api/search") == 0)
    {
        size_t pos =
            path.find("?id=");


        if (pos == string::npos)
        {
            return "{}";
        }


        int id =
            atoi(
                path.substr(
                    pos + 4
                ).c_str()
            );


        Patient* p =
            patients->searchPatient(id);


        if (p == NULL)
        {
            return
                "{\"found\":false}";
        }


        return
            "{\"found\":true,"
            "\"patient\":" +
            patientToJSON(*p) +
            "}";
    }


    // ========================================================
    // DISCHARGE
    // ========================================================

    if (method == "POST" &&
        path == "/api/discharge")
    {
        int id =
            atoi(
                getParam(
                    body,
                    "id"
                ).c_str()
            );


        Patient* p =
            patients->searchPatient(id);


        if (p == NULL)
        {
            return
                "{\"success\":false,"
                "\"message\":"
                "\"Patient not found\"}";
        }


        if (p->getStatus() !=
            "Treated")
        {
            return
                "{\"success\":false,"
                "\"message\":"
                "\"Patient must be treated first\"}";
        }


        p->setStatus(
            "Discharged"
        );


        emergencyQueue->
            removePatientByID(id);

        normalQueue->
            removePatientByID(id);


        history->push(
            "Patient " +
            to_string(id) +
            " discharged from hospital."
        );


        // ----------------------------------------------------
        // SAVE UPDATED DATA
        // ----------------------------------------------------

        FileManager::savePatients(
            patients->getPatientVector(),
            filename
        );


        return
            "{\"success\":true,"
            "\"message\":"
            "\"Patient discharged successfully\"}";
    }


    // ========================================================
    // DELETE PATIENT
    // ========================================================

    if (method == "POST" &&
        path == "/api/delete")
    {
        int id =
            atoi(
                getParam(
                    body,
                    "id"
                ).c_str()
            );


        if (!patients->patientExists(id))
        {
            return
                "{\"success\":false,"
                "\"message\":"
                "\"Patient not found\"}";
        }


        patients->deletePatient(id);


        emergencyQueue->
            removePatientByID(id);

        normalQueue->
            removePatientByID(id);


        history->push(
            "Patient " +
            to_string(id) +
            " record deleted."
        );


        // ----------------------------------------------------
        // SAVE UPDATED DATA
        // ----------------------------------------------------

        FileManager::savePatients(
            patients->getPatientVector(),
            filename
        );


        return
            "{\"success\":true,"
            "\"message\":"
            "\"Patient deleted successfully\"}";
    }


    // ========================================================
    // SORT BY PRIORITY
    // ========================================================

    if (method == "POST" &&
        path == "/api/sort-priority")
    {
        vector<Patient> list =
            patients->getPatientVector();


        sort(
            list.begin(),
            list.end(),
            [](const Patient& a,
               const Patient& b)
            {
                return
                    a.getPriority() >
                    b.getPriority();
            }
        );


        string result = "[";


        for (size_t i = 0;
             i < list.size();
             i++)
        {
            if (i > 0)
            {
                result += ",";
            }

            result +=
                patientToJSON(
                    list[i]
                );
        }


        result += "]";


        return
            "{\"success\":true,"
            "\"patients\":" +
            result +
            "}";
    }


    // ========================================================
    // SORT BY NAME
    // ========================================================

    if (method == "POST" &&
        path == "/api/sort-name")
    {
        vector<Patient> list =
            patients->getPatientVector();


        sort(
            list.begin(),
            list.end(),
            [](const Patient& a,
               const Patient& b)
            {
                return
                    a.getName() <
                    b.getName();
            }
        );


        string result = "[";


        for (size_t i = 0;
             i < list.size();
             i++)
        {
            if (i > 0)
            {
                result += ",";
            }

            result +=
                patientToJSON(
                    list[i]
                );
        }


        result += "]";


        return
            "{\"success\":true,"
            "\"patients\":" +
            result +
            "}";
    }


    // ========================================================
    // HISTORY
    // ========================================================

    if (method == "GET" &&
        path == "/api/history")
    {
        return historyJSON();
    }


    // ========================================================
    // UNKNOWN API REQUEST
    // ========================================================

    return
        "{\"error\":"
        "\"Unknown API request\"}";
}


// ============================================================
// SEND RESPONSE
// ============================================================

void WebServer::sendResponse(
    int client,
    string content,
    string contentType)
{
    string response =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: " +
        contentType +
        "; charset=UTF-8\r\n"
        "Content-Length: " +
        to_string(
            content.length()
        ) +
        "\r\n"
        "Access-Control-Allow-Origin: *\r\n"
        "Connection: close\r\n"
        "\r\n" +
        content;


    send(
        client,
        response.c_str(),
        response.length(),
        0
    );
}


// ============================================================
// SERVE HTML / CSS / JS
// ============================================================

void WebServer::serveFile(
    int client,
    string path)
{
    if (path == "/")
    {
        path =
            "/index.html";
    }


    string fileName =
        path.substr(1);


    // --------------------------------------------------------
    // FIND EXE DIRECTORY
    // --------------------------------------------------------

    char exePath[MAX_PATH];


    GetModuleFileNameA(
        NULL,
        exePath,
        MAX_PATH
    );


    string fullPath =
        exePath;


    size_t lastSlash =
        fullPath.find_last_of(
            "\\/"
        );


    if (lastSlash !=
        string::npos)
    {
        fullPath =
            fullPath.substr(
                0,
                lastSlash + 1
            );
    }


    fullPath +=
        fileName;


    // --------------------------------------------------------
    // OPEN FILE
    // --------------------------------------------------------

    ifstream file(
        fullPath,
        ios::binary
    );


    if (!file.is_open())
    {
        string response =
            "HTTP/1.1 404 Not Found\r\n"
            "Content-Type: text/plain\r\n"
            "Access-Control-Allow-Origin: *\r\n"
            "Connection: close\r\n"
            "\r\n"
            "404 File Not Found";


        send(
            client,
            response.c_str(),
            response.size(),
            0
        );

        return;
    }


    string content(
        (istreambuf_iterator<char>(
            file
        )),
        istreambuf_iterator<char>()
    );


    file.close();


    // --------------------------------------------------------
    // CONTENT TYPE
    // --------------------------------------------------------

    string contentType =
        "text/plain";


    if (fileName.find(".html") !=
        string::npos)
    {
        contentType =
            "text/html";
    }
    else if (fileName.find(".css") !=
             string::npos)
    {
        contentType =
            "text/css";
    }
    else if (fileName.find(".js") !=
             string::npos)
    {
        contentType =
            "application/javascript";
    }
    else if (fileName.find(".json") !=
             string::npos)
    {
        contentType =
            "application/json";
    }


    // --------------------------------------------------------
    // SEND FILE
    // --------------------------------------------------------

    string header =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: " +
        contentType +
        "\r\n"
        "Content-Length: " +
        to_string(
            content.size()
        ) +
        "\r\n"
        "Access-Control-Allow-Origin: *\r\n"
        "Connection: close\r\n"
        "\r\n";


    string response =
        header +
        content;


    send(
        client,
        response.c_str(),
        response.size(),
        0
    );
}


// ============================================================
// START SERVER
// ============================================================

void WebServer::start(int port)
{
    // ========================================================
    // LOAD SAVED PATIENTS FROM FILE
    // ========================================================

    cout << "\nLoading saved patient data...\n";


    vector<Patient> loadedPatients =
        FileManager::loadPatients(
            filename
        );


    cout << "Saved patients found: "
         << loadedPatients.size()
         << "\n";


    // ========================================================
    // RESTORE PATIENTS AND QUEUES
    // ========================================================

    for (size_t i = 0;
         i < loadedPatients.size();
         i++)
    {
        Patient p =
            loadedPatients[i];


        // ----------------------------------------------------
        // RESTORE LINKED LIST
        // ----------------------------------------------------

        if (!patients->patientExists(
                p.getPatientID()))
        {
            patients->addPatient(p);
        }


        // ----------------------------------------------------
        // RESTORE ONLY WAITING PATIENTS
        // ----------------------------------------------------

        if (p.getStatus() ==
            "Waiting")
        {
            // -----------------------------------------------
            // EMERGENCY QUEUE
            // -----------------------------------------------

            if (p.getPriority() >= 4)
            {
                if (!emergencyQueue->
                    containsPatient(
                        p.getPatientID()
                    ))
                {
                    emergencyQueue->
                        enqueue(p);
                }
            }

            // -----------------------------------------------
            // NORMAL QUEUE
            // -----------------------------------------------

            else
            {
                normalQueue->
                    enqueue(p);
            }
        }
    }


    cout <<
        "Patient data restored successfully.\n";


    cout <<
        "Emergency queue size: "
        << emergencyQueue->size()
        << "\n";


    cout <<
        "Normal queue size: "
        << normalQueue->size()
        << "\n";


    // ========================================================
    // WINDOWS SOCKET INITIALIZATION
    // ========================================================

    WSADATA wsa;


    if (WSAStartup(
            MAKEWORD(2, 2),
            &wsa
        ) != 0)
    {
        cout <<
            "WSAStartup failed.\n";

        return;
    }


    // ========================================================
    // CREATE SERVER SOCKET
    // ========================================================

    SOCKET serverSocket =
        socket(
            AF_INET,
            SOCK_STREAM,
            0
        );


    if (serverSocket ==
        INVALID_SOCKET)
    {
        cout <<
            "Socket creation failed.\n";


        WSACleanup();

        return;
    }


    // ========================================================
    // SERVER ADDRESS
    // ========================================================

    sockaddr_in serverAddress;


    memset(
        &serverAddress,
        0,
        sizeof(serverAddress)
    );


    serverAddress.sin_family =
        AF_INET;


    serverAddress.sin_addr.s_addr =
        INADDR_ANY;


    serverAddress.sin_port =
        htons(port);


    // ========================================================
    // BIND
    // ========================================================

    if (bind(
            serverSocket,
            (sockaddr*)&serverAddress,
            sizeof(serverAddress)
        ) == SOCKET_ERROR)
    {
        cout <<
            "Bind failed.\n";


        closesocket(
            serverSocket
        );


        WSACleanup();

        return;
    }


    // ========================================================
    // LISTEN
    // ========================================================

    if (listen(
            serverSocket,
            10
        ) == SOCKET_ERROR)
    {
        cout <<
            "Listen failed.\n";


        closesocket(
            serverSocket
        );


        WSACleanup();

        return;
    }


    // ========================================================
    // SERVER INFORMATION
    // ========================================================

    cout <<
        "\n=============================================\n";

    cout <<
        " SMART HOSPITAL C++ WEB BACKEND\n";

    cout <<
        "=============================================\n";

    cout <<
        "Server running at:\n";

    cout <<
        "http://localhost:"
        << port
        << "\n";

    cout <<
        "=============================================\n";


    // ========================================================
    // CLIENT REQUEST LOOP
    // ========================================================

    while (true)
    {
        SOCKET clientSocket =
            accept(
                serverSocket,
                NULL,
                NULL
            );


        if (clientSocket ==
            INVALID_SOCKET)
        {
            continue;
        }


        // ----------------------------------------------------
        // RECEIVE REQUEST
        // ----------------------------------------------------

        char buffer[16384];


        memset(
            buffer,
            0,
            sizeof(buffer)
        );


        int received =
            recv(
                clientSocket,
                buffer,
                sizeof(buffer) - 1,
                0
            );


        if (received <= 0)
        {
            closesocket(
                clientSocket
            );

            continue;
        }


        string request(
            buffer,
            received
        );


        // ----------------------------------------------------
        // EXTRACT METHOD AND PATH
        // ----------------------------------------------------

        size_t firstSpace =
            request.find(" ");


        size_t secondSpace =
            request.find(
                " ",
                firstSpace + 1
            );


        if (firstSpace ==
                string::npos ||
            secondSpace ==
                string::npos)
        {
            closesocket(
                clientSocket
            );

            continue;
        }


        string method =
            request.substr(
                0,
                firstSpace
            );


        string path =
            request.substr(
                firstSpace + 1,
                secondSpace -
                firstSpace - 1
            );


        // ----------------------------------------------------
        // EXTRACT REQUEST BODY
        // ----------------------------------------------------

        string body = "";


        size_t bodyStart =
            request.find(
                "\r\n\r\n"
            );


        if (bodyStart !=
            string::npos)
        {
            body =
                request.substr(
                    bodyStart + 4
                );
        }


        // ----------------------------------------------------
        // PROCESS REQUEST
        // ----------------------------------------------------

        string response;


        if (path.find("/api/") == 0)
        {
            response =
                handleRequest(
                    method,
                    path,
                    body
                );


            sendResponse(
                clientSocket,
                response
            );
        }
        else
        {
            serveFile(
                clientSocket,
                path
            );
        }


        // ----------------------------------------------------
        // CLOSE CLIENT CONNECTION
        // ----------------------------------------------------

        closesocket(
            clientSocket
        );
    }


    // ========================================================
    // CLEANUP
    // ========================================================

    closesocket(
        serverSocket
    );


    WSACleanup();
}
