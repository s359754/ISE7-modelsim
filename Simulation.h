#ifndef SIMULATION_H
#define SIMULATION_H
#include <cstdlib>
#include <iostream>
#include <string>
#include <bitset>
#include <cmath>
#include <fstream>
#include <sstream>
#include <vector>

class Simulation {

	public:
		void run(int num);
		void generateInputs(int bits, std::string inputName);
		void testRisultati(std::string architectureName, std::string inputName, std::string outputName);
	private:
		std::string convertToBinary(int num, int length);
		int convertToDec(std::string num);
		int num_bits;
};

#endif
