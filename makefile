CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pthread -g

payroll: main.o Employee.o Manager.o PayrollSystem.o
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f *.o payroll payroll.dat payroll.dat.tmp