#include "PayrollSystem.h"
#include <fstream>
#include <sstream>
#include <cstdio>
#include <chrono>
#include <unistd.h>   // fsync, close
#include <fcntl.h>    // open, O_WRONLY

void PayrollSystem::add(Employee* e) {
    std::lock_guard<std::mutex> lock(mtx);
    records.push_back(e);
}

size_t PayrollSystem::count() const {
    std::lock_guard<std::mutex> lock(mtx);
    return records.size();
}

bool PayrollSystem::saveToFile() {
    std::lock_guard<std::mutex> lock(mtx);
    std::string tmp = filename + ".tmp";
    {
        std::ofstream out(tmp, std::ios::trunc);
        if (!out) 
            return false;
        for (auto* e : records) 
            out << e->serialize() << '\n';
        out.flush();
        if (!out) 
            return false;                 // catch write failures
    }

    if (std::rename(tmp.c_str(), filename.c_str()) != 0) return false;  // atomic commit
    return true;
}

bool PayrollSystem::loadFromFile() {
    std::lock_guard<std::mutex> lock(mtx);
    std::ifstream in(filename);
    if (!in) return false;

    for (auto* e : records) delete e;
    records.clear();

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::istringstream ss(line);
        std::string tag; std::getline(ss, tag, '|');
        Employee* e = nullptr;
        if (tag == "Manager")         e = new Manager(0, "", 0, "", 0);
        else if (tag == "Engineer")   e = new Engineer(0, "", 0, 0, 0);
        else if (tag == "Contractor") e = new Contractor(0, "", 0, 0);
        if (e) { e->deserialize(line); records.push_back(e); }
    }
    return true;
}

void PayrollSystem::startAutoSave(int seconds) {
    running = true;
    saver = std::thread([this, seconds]() {
        while (running) {
            for (int i = 0; i < seconds * 10 && running; ++i)
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
            if (running) saveToFile();
        }
    });
}

void PayrollSystem::stopAutoSave() {
    running = false;
    if (saver.joinable()) saver.join();
    saveToFile();                                // final flush
}

PayrollSystem::~PayrollSystem() {
    stopAutoSave();                              // join thread BEFORE deleting records
    std::lock_guard<std::mutex> lock(mtx);
    for (auto* e : records) delete e;
}