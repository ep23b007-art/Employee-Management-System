#include "Employee.h"
#include <sstream>

Employee::Employee(int id, std::string name, double baseSalary)
    : id(id), name(std::move(name)), baseSalary(baseSalary) {}

Employee::Employee(const Employee& other)
    : id(other.id), name(other.name), baseSalary(other.baseSalary) {}

Employee& Employee::operator=(const Employee& other) {
    if (this != &other) {
        id = other.id;
        name = other.name;
        baseSalary = other.baseSalary;
    }
    return *this;
}

std::string Employee::serialize() const {
    std::ostringstream ss;
    ss << type() << '|' << id << '|' << name << '|' << baseSalary;
    return ss.str();
}

void Employee::deserialize(const std::string& line) {
    std::istringstream ss(line);
    std::string tag, field;
    std::getline(ss, tag, '|');
    std::getline(ss, field, '|'); id = std::stoi(field);
    std::getline(ss, name, '|');
    std::getline(ss, field, '|'); baseSalary = std::stod(field);
}

std::ostream& operator<<(std::ostream& os, const Employee& e) {
    os << e.type() << " #" << e.getId() << " pay=" << e.computePay();
    return os;
}
