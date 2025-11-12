debug=-g

g6: TestSpace.o Thermo.o 
	g++ -o g6  Thermo.o TestSpace.o

TestSpace.o: TestSpace.cpp counter.h Thermo.h
	g++ -c TestSpace.cpp

Thermo.o: Thermo.h Thermo.cpp
	g++ -c Thermo.cpp

