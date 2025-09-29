#pragma once

#include <unordered_map>
#include <stdint.h>
#include "CPU.h"
#include "Line.h"
#include "constants.h"
#include <limits>

// Here we declare a function pointer array to store the instructions
// Also a map so when parsing the file we can assign opcodes

// type for the function pointer array:
using InstrFn = int(*)(CPU&, Line&);

// Function pointer array, has all the instructions the cpu can run
extern InstrFn instructionSet[NUM_OPCODES];

// Map to store the instruction name -> numerical code relation
extern std::unordered_map<std::string, uint8_t> instructionMap;

// Puts the instructions into the array and registers the name -> number relation
void initInstructions();

// Calculate a for memory instructions
int calcular_a(CPU& cpu, Line& line);

// Instructions
int HALT(CPU& cpu, Line& line);
int IN(CPU& cpu, Line& line);
int OUT(CPU& cpu, Line& line);
int ADD(CPU& cpu, Line& line);
int SUB(CPU& cpu, Line& line);
int MUL(CPU& cpu, Line& line);
int DIV(CPU& cpu, Line& line);
int LD(CPU& cpu, Line& line);
int LDA(CPU& cpu, Line& line);
int LDC(CPU& cpu, Line& line);
int ST(CPU& cpu, Line& line);
int JLT(CPU& cpu, Line& line);
int JLE(CPU& cpu, Line& line);
int JGE(CPU& cpu, Line& line);
int JGT(CPU& cpu, Line& line);
int JEQ(CPU& cpu, Line& line);
int JNE(CPU& cpu, Line& line);
