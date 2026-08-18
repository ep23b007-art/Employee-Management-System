#pragma once
#include "Manager.h"          // pulls in Employee, Manager, Engineer, Contractor
#include <vector>
#include <thread>
#include <mutex>
#include <atomic>
#include <string>

class PayrollSystem {
    std::vector<Employee*> records;
    mutable std::mutex mtx;            // protects `records`
    std::thread saver;
    std::atomic<bool> running{false};
    std::string filename;

public:
    explicit PayrollSystem(std::string file) : filename(std::move(file)) {}
    ~PayrollSystem();

    PayrollSystem(const PayrollSystem&) = delete;
    PayrollSystem& operator=(const PayrollSystem&) = delete;

    void add(Employee* e);
    size_t count() const;
    bool saveToFile();
    bool loadFromFile();

    void startAutoSave(int seconds = 5);
    void stopAutoSave();
};