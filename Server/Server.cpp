
#include <windows.h>
#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include <memory>
#include <atomic>
#include "../Common/PipeProtocol.h"
#include "../Common/FileStorage.h"

using namespace std;

struct ClientHandlerArgs {
    HANDLE pipe;
    FileStorage* storage;
    vector<SRWLOCK>* locks;
    atomic<bool>* running;
};

void handleClient(ClientHandlerArgs args) {
    HANDLE pipe = args.pipe;
    FileStorage* storage = args.storage;
    auto locks = args.locks;
    auto running = args.running;

    DWORD bytesRead = 0, bytesWrite = 0;
    while (true) {
        Request req{};
        BOOL ok = ReadFile(pipe, &req, sizeof(req), &bytesRead, nullptr);
        if (!ok || bytesRead == 0) break;
        Response resp{};
        resp.status = 0;
        if (req.type == REQ_READ) {
            int idx = storage->findById(req.empId);
            if (idx < 0) { resp.status = 1; WriteFile(pipe, &resp, sizeof(resp), &bytesWrite, nullptr); }
            else {
                AcquireSRWLockShared(&(*locks)[idx]);
                employee e = storage->getByIndex(idx);
                resp.emp = e;
                WriteFile(pipe, &resp, sizeof(resp), &bytesWrite, nullptr);
                Request follow{};
                ReadFile(pipe, &follow, sizeof(follow), &bytesRead, nullptr);
                if (follow.type == REQ_RELEASE) {
                    ReleaseSRWLockShared(&(*locks)[idx]);
                } else if (follow.type == REQ_EXIT) {
                    ReleaseSRWLockShared(&(*locks)[idx]);
                    break;
                }
            }
        } else if (req.type == REQ_WRITE) {
            int idx = storage->findById(req.empId);
            if (idx < 0) { resp.status = 1; WriteFile(pipe, &resp, sizeof(resp), &bytesWrite, nullptr); }
            else {
                AcquireSRWLockExclusive(&(*locks)[idx]);
                employee e = storage->getByIndex(idx);
                resp.emp = e;
                WriteFile(pipe, &resp, sizeof(resp), &bytesWrite, nullptr);
                Request follow{};
                ReadFile(pipe, &follow, sizeof(follow), &bytesRead, nullptr);
                if (follow.type == REQ_DATA) {
                    storage->updateByIndex(idx, follow.emp);
                }
                Request final{};
                ReadFile(pipe, &final, sizeof(final), &bytesRead, nullptr);
                if (final.type == REQ_RELEASE) {
                    ReleaseSRWLockExclusive(&(*locks)[idx]);
                } else if (final.type == REQ_EXIT) {
                    ReleaseSRWLockExclusive(&(*locks)[idx]);
                    break;
                }
            }
        } else if (req.type == REQ_EXIT) {
            break;
        }
    }

    FlushFileBuffers(pipe);
    DisconnectNamedPipe(pipe);
    CloseHandle(pipe);
}

int main() {
    cout << "Server started\n";
    string filename;
    cout << "Enter file name: "; cin >> filename;
    int count;
    cout << "Enter employee count: "; cin >> count;
    vector<employee> v;
    for (int i = 0; i < count; ++i) {
        employee e{};
        cout << "Employee " << (i+1) << " ID: "; cin >> e.num;
        cout << "Name: "; string name; cin >> name;
        strncpy_s(e.name, name.c_str(), sizeof(e.name)-1);
        cout << "Hours: "; cin >> e.hours;
        v.push_back(e);
    }

    FileStorage storage(filename);
    storage.createFile(v);
    storage.load();
    storage.printAll();

    int clients;
    cout << "Enter client count: "; cin >> clients;

    vector<SRWLOCK> locks;
    locks.resize(storage.size());
    for (auto &l : locks) InitializeSRWLock(&l);

    vector<thread> threads;
    atomic<bool> running(true);

    for (int i = 0; i < clients; ++i) {
        HANDLE pipe = CreateNamedPipeA(
            PIPE_NAME,
            PIPE_ACCESS_DUPLEX,
            PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT,
            PIPE_UNLIMITED_INSTANCES,
            4096, 4096,
            0, nullptr);
        if (pipe == INVALID_HANDLE_VALUE) {
            cerr << "CreateNamedPipe failed\n";
            return 1;
        }

        STARTUPINFOA si{}; si.cb = sizeof(si);
        PROCESS_INFORMATION pi{};
        char cmdPath[MAX_PATH];
        GetModuleFileNameA(nullptr, cmdPath, MAX_PATH);
        string exePath(cmdPath);
        auto pos = exePath.find_last_of("\\/");
        string folder = (pos==string::npos) ? "" : exePath.substr(0,pos+1);
        string clientCmd = folder + "Client.exe";
        if (!CreateProcessA(nullptr, const_cast<char*>(clientCmd.c_str()), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) {
            cerr << "CreateProcess Client failed\n";
        } else {
            CloseHandle(pi.hThread);
            CloseHandle(pi.hProcess);
        }

        BOOL connected = ConnectNamedPipe(pipe, nullptr) ? TRUE : (GetLastError() == ERROR_PIPE_CONNECTED);
        if (!connected) {
            cerr << "ConnectNamedPipe failed\n";
            CloseHandle(pipe);
            continue;
        }

        ClientHandlerArgs args{pipe, &storage, &locks, &running};
        threads.emplace_back(handleClient, args);
    }

    cout << "Server is serving clients. Type 'exit' to stop after clients finish.\n";
    string cmd;
    while (true) {
        cout << "> "; cin >> cmd;
        if (cmd == "exit") break;
    }

    running = false;
    for (auto &t : threads) if (t.joinable()) t.join();

    cout << "All clients finished. Final file: \n";
    storage.load();
    storage.printAll();
    return 0;
}
