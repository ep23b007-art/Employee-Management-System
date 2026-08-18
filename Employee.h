#pragma once
#include <string>
#include <iostream>

class Employee {
protected:
    int id;
    std::string name;
    double baseSalary;

public:
    Employee(int id, std::string name, double baseSalary);
    virtual ~Employee() = default;

    // Rule of Three — meaningful here because derived types will hold
    // heap data (see Manager's char* below) to justify the deep copy.
    Employee(const Employee& other);
    Employee& operator=(const Employee& other);

    // Runtime polymorphism: each type computes pay differently.
    virtual double computePay() const = 0;
    virtual std::string type() const = 0;

    // Polymorphic clone — needed for deep-copying a vector of base pointers.
    virtual Employee* clone() const = 0;

    // Serialization hooks (Phase 3 fills these in).
    virtual std::string serialize() const;
    virtual void deserialize(const std::string& line);

    int getId() const { return id; }

    // Operator overloading — compare by pay, print nicely.
    bool operator<(const Employee& rhs) const { return computePay() < rhs.computePay(); }
    friend std::ostream& operator<<(std::ostream& os, const Employee& e);
};