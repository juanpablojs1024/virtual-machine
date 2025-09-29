#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include "Line.h"
#include "file.h"
#include "constants.h"
#include "CPU.h"
#include "instructions.h"
#include "menu.h"
#include "Command.h"

int main(int argc, char* argv[]){
	if(argc <= 1){
		std::cerr << "Provide executable please" << std::endl;
		return 1;
	}

	// Implement some convention for option arguments
	// For now we assume the first and only argument to be the file path
	bool trace = false;
	std::string programDir = argv[1];
	
	// Initialize instruictions function pointer array
	initInstructions();

	// File reading with file.h, needs error handling or smt
	std::vector<Line> lines = readFile(programDir);
	
	// If lines is empty, the file had no valid instruction lines and we exit
	if (lines.size() == 0){
		std::cerr << "File had no valid instructions" << std::endl;
		exit(EXIT_FAILURE);
	}

	// General arrays for tha machine
	int datos_Memoria[DATOS_MAXIMO] = {};
	datos_Memoria[0] = DATOS_MAXIMO - 1;
	int reg[NUMERO_REGISTROS] = {};

	int instruction_size = lines.size();
	Line* instrucciones_Memoria = new Line[instruction_size];

	std::copy(lines.begin(), lines.end(), instrucciones_Memoria);

	// CPU object
	CPU cpu;
	cpu.memory = datos_Memoria;
	cpu.registers = reg;

	// Main loop:
	// Running flag
	bool running = true;

	Command command;
	std::cout <<"\n Execution Machine (enter 'h' for help)";
	while(running){
		command = Command{};
		std::string option;
		std::cout <<"\n> ";
		std::getline(std::cin, option);
    	command = getCommand(option);
		int result {0};

		// switch to execute correct functionality given a command
		switch (command.cmd)
		{
		case 'c':
			printInstructions(command, instrucciones_Memoria, instruction_size);
			break;
		case 'e':
			// make arg1 compatible with function
			if (command.arg1 == -1) command.arg1 = 1;
			result = execute(cpu,instrucciones_Memoria, instruction_size, command.arg1, trace);
			break;
		case 't':
			// switch trace state
			trace = !trace;
			if (trace) std::cout << "Trace activated\n";
			else std::cout << "Trace deactivated\n";
			break;
		case 'g':
			// make arg1 compatible with function
			result = execute(cpu,instrucciones_Memoria, instruction_size, -1, trace);
			break;
		case 'h':
			print_menu();
			break;
		case 'f':
			running = !running;
			std::cout <<"\n Shuting Down Execution Machine . . .\n";
			break;
		case 'r':
			print_registers(cpu);
			break;
		case 'i':
			cleanUp(cpu);
			break;
		case 'd':
			// make arg1 compatible with function
			if (command.arg1 == -1) command.arg1 = 0;
			print_memory(cpu, command.arg1, command.arg2);
			break;
		default:
			// if unknown argument display help for user
			print_menu();
			break;
		}

		if(result != 0){
			running = false;
		}
	}
	delete[] instrucciones_Memoria;
	return 0;
}
