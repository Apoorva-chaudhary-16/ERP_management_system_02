CXX = g++
CXXFLAGS = -std=c++11 -pthread -Wall

all: erp

erp: main.o ERPSystem.o
	$(CXX) $(CXXFLAGS) -o erp main.o ERPSystem.o

main.o: main.cpp ERPSystem.h Student.h
	$(CXX) $(CXXFLAGS) -c main.cpp

ERPSystem.o: ERPSystem.cpp ERPSystem.h Student.h
	$(CXX) $(CXXFLAGS) -c ERPSystem.cpp

clean:
	rm -f *.o erp 
