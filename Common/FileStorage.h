
#pragma once
#include "Employee.h"
#include <string>
#include <vector>

class FileStorage {
public:
    explicit FileStorage(const std::string& filename);
    void createFile(const std::vector<employee>& employees);
    void load();
    int findById(int id) const;
    employee getByIndex(int index) const;
    void updateByIndex(int index, const employee& e);
    void printAll() const;
    size_t size() const;
private:
    std::string filename_;
    std::vector<employee> employees_;
};
