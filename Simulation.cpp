#include "Simulation.h"

//Riceve un numero postitivo num in ingresso e avvia la simulazione con l'architettura a num bit
void Simulation::run(int num) {
	std::string outputName, inputName, architectureName, renameCommand, editConstantsCommand;

	//Effettuo la simulazione solo con un numero di bit positivo
	if (num > 0) {

		//Costruisco il nome del file di testo che conterrà i vettori di input generati
		inputName = "input_vectors_";
		inputName.append (std::to_string(num));
		inputName.append ("bit.txt");
		//la stringa finale avrà il formato input_vectors_Xbit.txt

		//Costruisco il nome del file di testo che conterrà i vettori di output della simulazione
		outputName = "output_results_";
		outputName.append (std::to_string(num));
		outputName.append ("bit.txt");
		//la stringa finale avrà il formato output_results_Xbit.txt

		//definisco il nome dell'architettura che verrà usato nel file di log
		architectureName = "Architecture_";
		architectureName.append(std::to_string(num));
		architectureName.append("bit:\n");
		//la stringa finale avrà il formato Architecture_Xbit:

		//genero i vettori di input a num bit e li salvo nel file di testo input_vectors.txt
		Simulation::generateInputs(num, "input_vectors.txt");

		//costruisco il comando che modifica il file constants.vhd.
		//uso il comando sed di bash per cambiare nel file constants.vhd il numero di bit dell'architettura
		editConstantsCommand = "sed \'s/constant N : natural := [1-9]/constant N : natural := ";
		editConstantsCommand.append (std::to_string(num));
		editConstantsCommand.append("/\' \"constants.vhd\" > \"constants_temp.vhd\"");	//salvo il cambiamento in un file temporaneo
		system(editConstantsCommand.data());
		system("cat constants_temp.vhd > constants.vhd");	//sostituisco il file originale
		system("rm constants_temp.vhd");

		//avvio la simulazione facendo eseguire a modelsim lo script compile.do
		system ("source \"/eda/scripts/init_questa_core_prime\" ; vsim -c -do compile.do" );

		//rinomino il file con i vettori di input generati
		renameCommand = "mv input_vectors.txt ";
		renameCommand.append(inputName);	//il comando finale avrà il formato "mv input_vectors.txt input_vectors_Xbit.txt"
		system(renameCommand.data());

		//rinomino il file con i vettori di output
		renameCommand = "mv output_results.txt ";
		renameCommand.append(outputName);	//il comando finale avrà il formato "mv output_results.txt output_results_Xbit.txt"
		system(renameCommand.data());

		//Creo il file di log e verifico che la simulazione abbia prodotto i risultati aspettati
		Simulation::testRisultati(architectureName, inputName, outputName);
	}
	else {
		std::cout << "Error. number of bits must be greater than zero.\n";
	}
}

//Riceve un numero decimale num in ingressoo e lo converte in binario con lunghezza in bit length
std::string Simulation::convertToBinary(int num, int length) {
	std::string numBin = "";
	int temp = num;
	int i = 0;
	//creo una stringa di tutti zeri di lunghezza length
	for (int i = 0; i<length; i++) {
		numBin.append("0");
	}
	//continuo a dividere il numero decimale per due finché non arriva a zero
	while (temp != 0) {
		numBin[length-1-i] = (char)((temp%2)+48);
		temp = temp/2;
		i++;
	}
	return numBin;
}

//Riceve un numero positivo bits e il nome di un file inputName;
//genera e scrive nel file tutte le possibili combinazioni di due numeri a bits bit
void Simulation::generateInputs(int bits, std::string inputName) {
	std::ofstream outputFile(inputName);
	if (outputFile.is_open()) {	//controllo che il file sia apribile in scrittura
	if (bits <= 0) {
		std::cout << "Error. Number of bits must be greater than zero.\n";
	}
	else {
		std::string binNum,binNum2,command;
		num_bits = bits;
		for (int i = 0; i<pow(2.0,num_bits); i++) {
			//genero il primo addendo e lo converto in binario
			binNum = convertToBinary(i,num_bits);
			//per questo addendo genero ogni possibile combinazione con il secondo addendo
			for (int j = 0; j<pow(2.0,num_bits); j++) {
				//costruisco una stringa per ogni combinazione, distanziando gli addendi con uno spazio
				command = "";
				command.append(binNum);
				command.append(" ");
				binNum2 = convertToBinary(j,num_bits);
				command.append (binNum2);
				command.append ("\n");		//la stringa avrà formato ABCD EFGH\n
				//aggiungo la stringa al file di input_vectors
				outputFile << command.data();
			}

		}
	}
	outputFile.close();
	}
	else std::cout << "Error. File " << inputName << " could not be opened.\n";
}

//Riceve un numero binario num in ingresso e lo converte in decimale intero positivo
int Simulation::convertToDec(std::string num) {
	int out = 0;
	for (int i = 0; i<num.length(); i++) {
		if (num[num.length()-1-i] == '1') {
			out += pow(2.0,i);
		}
	}
	return out;
}

//Riceve il nome dell'architettura corrente, il nome del file di vettori di input generati e il nome del file dei risultati
// della simulazione, confronta i risultati con i valori aspettati e genera un file di log riportando possibili discrepanze
void Simulation::testRisultati(std::string architectureName, std::string inputName, std::string outputName) {
	std::string logName = "log.txt";
	std::string line,outline;

	int num1,num2,res;

	//provo ad aprire il file di log in uscita, e i file input_vectors e output_results in ingresso
	std::ofstream logFile;
	//appendo alla fine del file di log in modo da non sovrascrivere i risultati di simulazioni precedenti
	logFile.open(logName,std::ios::app);
	std::ifstream inputFile(inputName);
	std::ifstream outputFile(outputName);
	if (logFile.is_open()) {
	if (inputFile.is_open()) {
	if (outputFile.is_open()) {
		logFile << architectureName;
		logFile << "\n";
		int numErrori = 0;
		//leggo dal file di input generati fino a EOF
		while (std::getline(inputFile, line)) {	//prendo una riga dal file di input_vectors
			std::getline(outputFile, outline);	//prendo una riga dal file di output_results
			std::istringstream iss(line);
			std::vector<std::string> columns;
			std::string column;
			while (std::getline(iss, column, ' ' )) {	//estraggo i due addendi dalla riga del file input_vectors
				columns.push_back(column);
			}
			//converto in decimale i due addendi e il risultato della simulazione
			num1 = Simulation::convertToDec(columns[0]);
			num2 = Simulation::convertToDec(columns[1]);
			res = Simulation::convertToDec(outline);
			//Se il risultato della simulazione non coincide con il risultato aspettato...
			if (num1+num2 != res) {
				numErrori++;
				//riporto l'errore nel report e il risultato aspettato
				logFile << "Error. " << columns[0] << " + " << columns[1] << " != " << Simulation::convertToBinary(num1+num2,num_bits+1) << ". Actual result was " << outline << "\n";
			}
		}
		//Se tutti i risultati della simulazione sono risultati corretti, lo notifico nel report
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

