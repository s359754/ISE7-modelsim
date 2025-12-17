#include "Simulation.h"

void Simulation::run(int num) {
	std::string outputName, inputName, architectureName, renameCommand, editConstantsCommand;

	if (num > 0) {

		inputName = "input_vectors_";
		inputName.append (std::to_string(num));
		inputName.append ("bit.txt");

		outputName = "output_results_";
		outputName.append (std::to_string(num));
		outputName.append ("bit.txt");

		architectureName = "Architecture_";
		architectureName.append(std::to_string(num));
		architectureName.append("bit:\n");

		Simulation::generateInputs(num, "input_vectors.txt");

		editConstantsCommand = "sed \'s/constant N : natural := [1-9]/constant N : natural := ";
		editConstantsCommand.append (std::to_string(num));
		editConstantsCommand.append("/\' \"constants.vhd\" > \"constants_temp.vhd\"");
		system(editConstantsCommand.data());
		system("cat constants_temp.vhd > constants.vhd");
		system("rm constants_temp.vhd");

		system ("source \"/eda/scripts/init_questa_core_prime\" ; vsim -c -do compile.do" );

		renameCommand = "mv input_vectors.txt ";
		renameCommand.append(inputName);
		system(renameCommand.data());

		renameCommand = "mv \"output_results.txt\" \"";
		renameCommand.append(outputName);
		renameCommand.append("\"");
		system(renameCommand.data());

		Simulation::testRisultati(architectureName, inputName, outputName);
	}
	else {
		std::cout << "Error. number of bits must be greater than zero.\n";
	}
}

std::string Simulation::convertToBinary(int num, int length) {
	std::string numBin = "";
	int temp = num;
	int i = 0;
	for (int i = 0; i<length; i++) {
		numBin.append("0");
	}
	while (temp != 0) {
		numBin[length-1-i] = (char)((temp%2)+48);
		temp = temp/2;
		i++;
	}
	return numBin;
}

void Simulation::generateInputs(int bits, std::string inputName) {
	std::ofstream outputFile(inputName);
	if (outputFile.is_open()) {
	if (bits <= 0) {
		std::cout << "Error. Number of bits must be greater than zero.\n";
	}
	else {
		std::string binNum,binNum2,command;
		num_bits = bits;
		for (int i = 0; i<pow(2.0,num_bits); i++) {
			binNum = convertToBinary(i,num_bits);
			for (int j = 0; j<pow(2.0,num_bits); j++) {
				command = "";
				command.append(binNum);
				command.append(" ");
				binNum2 = convertToBinary(j,num_bits);
				command.append (binNum2);
				command.append ("\n");
				outputFile << command.data();
			}

		}
	}
	outputFile.close();
	}
	else std::cout << "Error. File " << inputName << " could not be opened.\n";
}

int Simulation::convertToDec(std::string num) {
	int out = 0;
	for (int i = 0; i<num.length(); i++) {
		if (num[num.length()-1-i] == '1') {
			out += pow(2.0,i);
		}
	}
	return out;
}

void Simulation::testRisultati(std::string architectureName, std::string inputName, std::string outputName) {
	std::string logName = "log.txt";
	std::string line,outline;

	int num1,num2,res;

	std::ofstream logFile;
	logFile.open(logName,std::ios::app);
	std::ifstream inputFile(inputName);
	std::ifstream outputFile(outputName);
	if (logFile.is_open()) {
	if (inputFile.is_open()) {
	if (outputFile.is_open()) {
		logFile << architectureName;
		logFile << "\n";
		int numErrori = 0;
		while (std::getline(inputFile, line)) {
			std::getline(outputFile, outline);
			std::istringstream iss(line);
			std::vector<std::string> columns;
			std::string column;
			while (std::getline(iss, column, ' ' )) {
				columns.push_back(column);
			}
			num1 = Simulation::convertToDec(columns[0]);
			num2 = Simulation::convertToDec(columns[1]);
			res = Simulation::convertToDec(outline);
			if (num1+num2 != res) {
				numErrori++;
				logFile << "Error. " << columns[0] << " + " << columns[1] << " != " << Simulation::convertToBinary(num1+num2,num_bits+1) << ". Actual result was " << outline << "\n";
			}
		}
		if (numErrori == 0) logFile << "Non si sono verificati errori.\n";
		logFile << "----------------------------------\n\n";
		outputFile.close();
		inputFile.close();
		logFile.close();
	}
	else {
		std::cout << "Error. file " << outputName << " could not be opened.";
		inputFile.close();
		logFile.close();
	}
	}
	else {
		std::cout << "Error. file " << inputName << " could not be opened.";
		logFile.close();
	}
	}
	else std::cout << "Error. file " << logName << " could not be opened.";
}
