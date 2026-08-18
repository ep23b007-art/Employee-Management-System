#include "PayrollSystem.h"
#include <iostream>
#include <chrono>
#include <thread>

int main() {
    PayrollSystem sys("payroll.dat");

    // Generate 500 employee records.
    for (int i = 0; i < 500; ++i) {
        int t = i % 3;

        if (t == 0) {
            sys.add(new Manager(
                i, "M" + std::to_string(i),
                90000, "Eng", 15000
            ));
        }
        else if (t == 1) {
            sys.add(new Engineer(
                i, "E" + std::to_string(i),
                80000, 10, 50
            ));
        }
        else {
            sys.add(new Contractor(
                i, "C" + std::to_string(i),
                160, 45
            ));
        }
    }

    std::cout << "Records: "
              << sys.count() << "\n";

    // Measure repeated save/load operations.
    int ops = 0;
    int mismatches = 0;

    auto t0 = std::chrono::steady_clock::now();

    for (int r = 0; r < 20; ++r) {
        sys.saveToFile();
        ops += 500;

        PayrollSystem check("payroll.dat");
        check.loadFromFile();

        if (check.count() != sys.count()) {
            mismatches++;
        }

        ops += 500;
    }

    auto t1 = std::chrono::steady_clock::now();

    double ms =
        std::chrono::duration<double, std::milli>(
            t1 - t0
        ).count();

    std::cout << ops
              << " record read/write ops, "
              << mismatches
              << " mismatches, "
              << ms
              << " ms total\n";

    // Test background auto-save.
    sys.startAutoSave(5);

    std::this_thread::sleep_for(
        std::chrono::seconds(12)
    );

    sys.stopAutoSave();

    return 0;
}