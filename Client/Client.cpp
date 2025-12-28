
#include <windows.h>
#include <iostream>
#include <string>
#include "../Common/PipeProtocol.h"

using namespace std;

int main() {
    cout << "Client started, attempting to connect to pipe...\n";
    HANDLE pipe = CreateFileA(PIPE_NAME, GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr);
    if (pipe == INVALID_HANDLE_VALUE) {
        cerr << "Unable to open pipe. Is server running?\n";
        return 1;
    }
    cout << "Connected to server.\n";

    while (true) {
        cout << "Choose: 1-Read 2-Modify 3-Exit: ";
        int cmd; cin >> cmd;
        if (cmd == 1) {
            cout << "Enter employee ID: ";
            int id; cin >> id;
            Request r{}; r.type = REQ_READ; r.empId = id;
            DWORD bw=0, br=0;
            WriteFile(pipe, &r, sizeof(r), &bw, nullptr);
            Response resp{};
            ReadFile(pipe, &resp, sizeof(resp), &br, nullptr);
            if (resp.status != 0) {
                cout << "Not found\n";
                continue;
            }
            cout << "Record: ID=" << resp.emp.num << " Name=" << resp.emp.name << " Hours=" << resp.emp.hours << endl;
            cout << "Press ENTER to release..."; string dummy; getline(cin,dummy); getline(cin,dummy);
            Request rel{}; rel.type = REQ_RELEASE; rel.empId = id;
            WriteFile(pipe, &rel, sizeof(rel), &bw, nullptr);
        } else if (cmd == 2) {
            cout << "Enter employee ID: ";
            int id; cin >> id;
            Request r{}; r.type = REQ_WRITE; r.empId = id;
            DWORD bw=0, br=0;
            WriteFile(pipe, &r, sizeof(r), &bw, nullptr);
            Response resp{};
            ReadFile(pipe, &resp, sizeof(resp), &br, nullptr);
            if (resp.status != 0) { cout << "Not found\n"; continue; }
            cout << "Current: ID=" << resp.emp.num << " Name=" << resp.emp.name << " Hours=" << resp.emp.hours << endl;
            employee newe = resp.emp;
            cout << "New name: "; string nm; cin >> nm; strncpy_s(newe.name, nm.c_str(), sizeof(newe.name)-1);
            cout << "New hours: "; double h; cin >> h; newe.hours = h;
            Request data{}; data.type = REQ_DATA; data.empId = id; data.emp = newe;
            WriteFile(pipe, &data, sizeof(data), &bw, nullptr);
            cout << "Press ENTER to release..."; string s; getline(cin,s); getline(cin,s);
            Request rel{}; rel.type = REQ_RELEASE; rel.empId = id;
            WriteFile(pipe, &rel, sizeof(rel), &bw, nullptr);
        } else {
            Request r{}; r.type = REQ_EXIT; DWORD bw=0; WriteFile(pipe, &r, sizeof(r), &bw, nullptr); break;
        }
    }

    CloseHandle(pipe);
    return 0;
}
