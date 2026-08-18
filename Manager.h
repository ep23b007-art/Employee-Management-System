#pragma once
#include "Employee.h"
#include <cstring>
#include <utility>

// Manager owns heap memory through char*,
// so deep copying is required.
class Manager : public Employee {
    char* department;
    double bonus;

    void setDepartment(const char* d) {
        delete[] department;
        department = new char[std::strlen(d) + 1];
        std::strcpy(department, d);
    }

public:
    Manager(int id, std::string name, double baseSalary,
            const char* dept, double bonus)
        : Employee(id, std::move(name), baseSalary),
          department(nullptr),
          bonus(bonus) {
        setDepartment(dept);
    }

    Manager(const Manager& o)
        : Employee(o),
          department(nullptr),
          bonus(o.bonus) {
        setDepartment(o.department);
    }

    Manager& operator=(const Manager& o) {
        if (this != &o) {
            Employee::operator=(o);
            setDepartment(o.department);
            bonus = o.bonus;
        }
        return *this;
    }

    ~Manager() override {
        delete[] department;
    }

    double computePay() const override {
        return baseSalary + bonus;
    }

    std::string type() const override {
        return "Manager";
    }

    Employee* clone() const override {
        return new Manager(*this);
    }

    std::string serialize() const override;
    void deserialize(const std::string& line) override;
};


// Engineer
class Engineer : public Employee {
    double overtimeHours;
    double overtimeRate;

public:
    Engineer(int id, std::string name, double baseSalary,
             double oh, double orate)
        : Employee(id, std::move(name), baseSalary),
          overtimeHours(oh),
          overtimeRate(orate) {
    }

    double computePay() const override {
        return baseSalary + overtimeHours * overtimeRate;
    }

    std::string type() const override {
        return "Engineer";
    }

    Employee* clone() const override {
        return new Engineer(*this);
    }

    std::string serialize() const override;
    void deserialize(const std::string& line) override;
};


// Contractor
class Contractor : public Employee {
    double hoursWorked;
    double hourlyRate;

public:
    Contractor(int id, std::string name, double hw, double hr)
        : Employee(id, std::move(name), 0.0),
          hoursWorked(hw),
          hourlyRate(hr) {
    }

    double computePay() const override {
        return hoursWorked * hourlyRate;
    }

    std::string type() const override {
        return "Contractor";
    }

    Employee* clone() const override {
        return new Contractor(*this);
    }

    std::string serialize() const override;
    void deserialize(const std::string& line) override;
};