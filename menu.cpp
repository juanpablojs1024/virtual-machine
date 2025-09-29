#include <iostream>
#include "menu.h"
#include "Line.h"
#include "constants.h"
#include "instructions.h"
#include <cctype>
#include <algorithm>
#include <iomanip>

//print the manual of the Execution Machine
void print_menu(){
    std::cout << "\nCommands:\n";
    std::cout << "\t(e) Execute <n>\t\tExecute n instructions (default: n = 1)\n";
    std::cout << "\t(g) Go \t\t\tExecute all remaining instructions\n";
    std::cout << "\t(r) Registers \t\tShow the contents of the registers\n";
    std::cout << "\t(c) Code <b [n]> \tDisplay n instructions starting from instruction b (default: n = 1)\n";
    std::cout << "\t(d) Data <b [n]> \tDisplay n data values starting from data item b (default: n = 1)\n";
    std::cout << "\t(t) Trace \t\tPrint instructions as they are executed\n";
    std::cout << "\t(i) Init \t\tRestart the simulator for a new execution\n";
    std::cout << "\t(h) Help \t\tShow this help manual\n";
    std::cout << "\t(f) Finish \t\tTerminate execution and exit the machine\n";
}

//function to execute a specific number of lines or the remaining lines
int execute(CPU& cpu,Line*& instrucciones_Memoria, int instruction_size, int n, bool trace){
    //the loop is given an integer n for the number of lines that want to be executed
    //if n=-1, the Execution machine will execute the remaining lines
    while(n && cpu.registers[PC_REGISTRO] < instruction_size){
		int result;
		// Run Instruction
		Line currentLine = instrucciones_Memoria[cpu.registers[PC_REGISTRO]];
		
		result = instructionSet[currentLine.opcode](cpu, currentLine);

        //if trace is active print the line that executes
		if (trace){
			std::cout << "Line Number: " << currentLine.lineNumber << '\t' <<
			"Instruction: " << currentLine.instruction<< '\t' <<
			"Param 1: " << currentLine.paramA<< '\t' <<
			"Param 2: " << currentLine.paramB<< '\t' <<
			"Param 3: " << currentLine.paramC<< '\n';
		}

        //update the register that has the line of execution
		cpu.registers[PC_REGISTRO] += 1;
        //if result ==1, it means that HALT has been read
		if (result == 1){
			std::cout << "Program has ended succesfully";
            // cleanUp(cpu);
			return 0;
		}
        // result =2 if there was a error in the execution line
        if (result == 2){
			std::cout << "Program Encounterd an error" << std::endl;
			return 2;
		}
        n --;
	}
    if (trace && n != 0 ){
			std::cout << "Line Number: " << instrucciones_Memoria[instruction_size-1].lineNumber << '\t' <<
			"Instruction: " << instrucciones_Memoria[instruction_size-1].instruction<< '\t' <<
			"Param 1: " << instrucciones_Memoria[instruction_size-1].paramA<< '\t' <<
			"Param 2: " << instrucciones_Memoria[instruction_size-1].paramB<< '\t' <<
			"Param 3: " << instrucciones_Memoria[instruction_size-1].paramC<< '\n';
	}
    return 0;
}

int printInstructions(Command command, Line*& instrucciones_Memoria, int instruction_size) {
    // Exit function if incompatible values
    if (command.arg1 < -1 || command.arg2 <= 0) return 0;
    // Make arguments compatible with function
    if (command.arg1 == -1) command.arg1 = 0;
    // Run loop from the given arg1 an arg2 ammount of times
    for (int i = 0; i < command.arg2 && i + command.arg1 < instruction_size; i++) {
        std::cout << " " << instrucciones_Memoria[i+command.arg1].lineNumber << ":\t"
                  << instrucciones_Memoria[i+command.arg1].instruction << "\t"
                  << instrucciones_Memoria[i+command.arg1].paramA << ",";
        // Give the correct format to each instruction
        if (static_cast<int>(instrucciones_Memoria[i + command.arg1].opcode) <= 6) {
            std::cout << instrucciones_Memoria[i+command.arg1].paramB << ","
                      << instrucciones_Memoria[i+command.arg1].paramC << "\n";
        } else {
            std::cout << std::setw(3) << instrucciones_Memoria[i+command.arg1].paramB << "("
                      << instrucciones_Memoria[i+command.arg1].paramC << ")"
                      << std::noshowpos << "\n";
        }
    }
    return 0;
}

//Method that will print the registers
void print_registers(CPU& cpu){
    std::cout<<"\nRegistro[0]="<<cpu.registers[0];
    std::cout<<"\tRegistro[1]="<<cpu.registers[1];
    std::cout<<"\tRegistro[2]="<<cpu.registers[2];
    std::cout<<"\tRegistro[3]="<<cpu.registers[3];
    std::cout<<"\nRegistro[4]="<<cpu.registers[4];
    std::cout<<"\tRegistro[5]="<<cpu.registers[5];
    std::cout<<"\tRegistro[6]="<<cpu.registers[6];
    std::cout<<"\tRegistro[7]="<<cpu.registers[7];
}

//method that will print a specific number of data in memory, beginning with 
// the position b for n times. 
void print_memory(CPU& cpu, int b, int n){
    for (int i=b; i<b+n; i++){
        std::cout<<"\n\t"<<i<<":\t"<<cpu.memory[i];
    }
}


//Method to restart the Execution Machine
void cleanUp(CPU& cpu){
    for (unsigned int i = 0; i < NUMERO_REGISTROS; i++){
        cpu.registers[i] = 0;
    }

    for (unsigned int i = 0; i < DATOS_MAXIMO; i++){
        cpu.memory[i] = 0;
    }

    cpu.memory[0] = DATOS_MAXIMO -1;
}