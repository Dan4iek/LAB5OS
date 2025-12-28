
#include "FileStorage.h"
#include <fstream>
#include <iostream>
#include <stdexcept>

FileStorage::FileStorage(const std::string& filename) : filename_(filename) {}

void FileStorage::createFile(const std::vector<employee>& employees) {
    std::ofstream ofs(filename_, std::ios::binary | std::ios::trunc);
    if (!ofs) throw std::runtime_error("Cannot create file");
    for (auto &e : employees) {
        ofs.write(reinterpret_cast<const char*>(&e), sizeof(e));
    }
    ofs.close();
    employees_ = employees;
}

void FileStorage::load() {
    employees_.clear();
    std::ifstream ifs(filename_, std::ios::binary);
    if (!ifs) throw std::runtime_error("Cannot open file");
    employee e;
    while (ifs.read(reinterpret_cast<char*>(&e), sizeof(e))) {
        employees_.push_back(e);
    }
    ifs.close();
}

int FileStorage::findById(int id) const {
    for (size_t i = 0; i < employees_.size(); ++i) {
        if (employees_[i].num == id) return static_cast<int>(i);
    }
    return -1;
}

employee FileStorage::getByIndex(int index) const {
    return employees_.at(index);
}

void FileStorage::updateByIndex(int index, const employee& e) {
    employees_.at(index) = e;
    std::fstream fs(filename_, std::ios::binary | std::ios::in | std::ios::out);
    if (!fs) throw std::runtime_error("Cannot open file for update");
    fs.seekp(static_cast<std::streamoff>(index) * sizeof(employee), std::ios::beg);
    fs.write(reinterpret_cast<const char*>(&e), sizeof(e));
    fs.flush();
    fs.close();
}

void FileStorage::printAll() const {
    std::cout << "Current file contents:\n";
    for (auto &e : employees_) {
        std::cout << "ID: " << e.num << " Name: " << e.name << " Hours: " << e.hours << "\n";
    }
}

size_t FileStorage::size() const { return employees_.size(); }
