CXX = g++
CXXFLAGS = -Wall -std=c++11 -g

all: main

main: main.o bard.o
	$(CXX) $(CXXFLAGS) -o main main.o bard.o

main.o: main.cpp bard.h
	$(CXX) $(CXXFLAGS) -c main.cpp

bard.o: bard.cpp bard.h
	$(CXX) $(CXXFLAGS) -c bard.cpp

clean:
	rm -f main *.o bard.o main

.PHONY: all clean
