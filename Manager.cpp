#include "Manager.h"
#include <sstream>

std::string Manager::serialize() const {
    std::ostringstream ss;
    ss << "Manager|" << id << '|' << name << '|' << baseSalary
       << '|' << department << '|' << bonus;
    return ss.str();
}
void Manager::deserialize(const std::string& line) {
    std::istringstream ss(line);
    std::string tag, dept, f;
    std::getline(ss, tag, '|');
    std::getline(ss, f, '|');   id = std::stoi(f);
    std::getline(ss, name, '|');
    std::getline(ss, f, '|');   baseSalary = std::stod(f);
    std::getline(ss, dept, '|'); setDepartment(dept.c_str());
    std::getline(ss, f, '|');   bonus = std::stod(f);
}

std::string Engineer::serialize() const {
    std::ostringstream ss;
    ss << "Engineer|" << id << '|' << name << '|' << baseSalary
       << '|' << overtimeHours << '|' << overtimeRate;
    return ss.str();
}
void Engineer::deserialize(const std::string& line) {
    std::istringstream ss(line);
    std::string tag, f;
    std::getline(ss, tag, '|');
    std::getline(ss, f, '|'); id = std::stoi(f);
    std::getline(ss, name, '|');
    std::getline(ss, f, '|'); baseSalary = std::stod(f);
    std::getline(ss, f, '|'); overtimeHours = std::stod(f);
    std::getline(ss, f, '|'); overtimeRate = std::stod(f);
}

std::string Contractor::serialize() const {
    std::ostringstream ss;
    ss << "Contractor|" << id << '|' << name << '|' << baseSalary
       << '|' << hoursWorked << '|' << hourlyRate;
    return ss.str();
}
void Contractor::deserialize(const std::string& line) {
    std::istringstream ss(line);
    std::string tag, f;
    std::getline(ss, tag, '|');
    std::getline(ss, f, '|'); id = std::stoi(f);
    std::getline(ss, name, '|');
    std::getline(ss, f, '|'); baseSalary = std::stod(f);
    std::getline(ss, f, '|'); hoursWorked = std::stod(f);
    std::getline(ss, f, '|'); hourlyRate = std::stod(f);
}
