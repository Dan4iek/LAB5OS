
#pragma once
#include "Employee.h"

constexpr int PIPE_BUF_SIZE = 512;
constexpr const char* PIPE_NAME = R"(\\.\pipe\EmployeePipe)";

enum RequestType {
    REQ_READ = 1,
    REQ_WRITE = 2,
    REQ_DATA = 3,
    REQ_RELEASE = 4,
    REQ_EXIT = 5
};

struct Request {
    int32_t type;
    int32_t empId;
    employee emp;
};

struct Response {
    int32_t status;
    employee emp;
};
