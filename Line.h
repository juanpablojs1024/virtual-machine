#pragma once
#include <string>
#include <stdint.h>

// Line struct used to represent a line in our assembly
struct Line{
	unsigned int lineNumber;
	std::string instruction;
	int paramA;
	int paramB;
	int paramC;
	uint8_t opcode;
};
