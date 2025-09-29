#pragma once
#include <fstream>
#include <vector>
#include <string>
#include <regex>
#include <stdint.h>
#include <iostream>
#include "Line.h"

// All the functinality needed to read a file for execution

// Variables
extern std::regex pattern;

// Functions
std::vector<Line> readFile(std::string path);
Line makeLineFromMatch(std::smatch match);

uint8_t getOpcode(std::string instruction);