main : main.o Simulation.o
	g++ -o main main.o Simulation.o

main.o : main.cpp Simulation.h
	g++ -c main.cpp

Simulation.o : Simulation.cpp Simulation.h
	g++ -c Simulation.cpp

