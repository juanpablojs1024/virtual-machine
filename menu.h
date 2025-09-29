#include <iostream>
#include "Line.h"
#include "CPU.h"
#include "Command.h"

void print_menu();
int execute(CPU& cpu,Line*& instrucciones_Memoria, int instruction_size, int n, bool trace);
void print_registers(CPU& cpu);
void print_memory(CPU& cpu, int b, int n);
int printInstructions(Command command, Line*& instrucciones_Memoria, int instruction_size);
void cleanUp(CPU& cpu);