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
		//Riceve un numero postitivo num in ingresso e avvia la simulazione con l'architettura a num bit
		void run(int num);

		//Riceve un numero positivo bits e il nome di un file inputName;
		//genera e scrive nel file tutte le possibili combinazioni di due numeri a bits bit
		void generateInputs(int bits, std::string inputName);

		//Riceve il nome dell'architettura corrente, il nome del file di vettori di input generati e il nome del file dei risultati
		// della simulazione, confronta i risultati con i valori aspettati e genera un file di log riportando possibili discrepanze
		void testRisultati(std::string architectureName, std::string inputName, std::string outputName);
	private:
		//Riceve un numero decimale num in ingressoo e lo converte in binario con lunghezza in bit length
		std::string convertToBinary(int num, int length);

		//Riceve un numero binario num in ingresso e lo converte in decimale intero positivo
		int convertToDec(std::string num);

		int num_bits;
};

#endif
