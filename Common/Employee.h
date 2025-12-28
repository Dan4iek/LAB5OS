
#pragma once
#include <cstdint>

#pragma pack(push,1)
struct employee {
    int32_t num;
    char name[10];
    double hours;
};
#pragma pack(pop)
