#include "file.h"
#include "Line.h"
#include "instructions.h"

std::regex pattern(
	R"(^\s*(\d+):\s*([A-Za-z]+)\s+(-?\d+)\s*,\s*(-?\d+)\s*(?:,|\()\s*(-?\d+)\s*\)?)", 
	std::regex::icase
);

std::vector<Line> readFile(std::string path){
	std::vector<Line> lines;
	std::ifstream program;
	program.open(path);

	if (!program){
		std::cerr << "File couldn't open" << std::endl;
		exit(EXIT_FAILURE);
		return {}; // If empty vector returned, take as error
	}

	std::string programStr;

	while (std::getline(program, programStr)){
		std::smatch matches;
		//Get rid of any spaces at the beggining of the line
		while(programStr[0] == ' '){
			programStr.erase(0,1);
		}
		// Ignore lines that start with * or not a number as these are comments
		if (programStr[0] != '*' && programStr[0] > 47 && programStr[0] < 58 ){ 
			if (std::regex_search(programStr, matches, pattern)){
				lines.push_back(makeLineFromMatch(matches));
			}
		}
	}
	program.close();

	std::sort(lines.begin(), lines.end(), [](const Line& a, const Line& b) {
        return a.lineNumber < b.lineNumber;
    });
	return lines;
}

Line makeLineFromMatch(std::smatch match){
	Line line;
	line.lineNumber = std::stoi(match[1]);
	line.instruction = match[2];
	line.paramA = std::stoi(match[3]);
	line.paramB = std::stoi(match[4]);
	line.paramC = std::stoi(match[5]);

	line.opcode = getOpcode(line.instruction);
	return line;
}

uint8_t getOpcode(std::string instruction){
	// Capitalize string
	std::string capital;
	for (char &c : instruction) {
        capital += std::toupper(static_cast<unsigned char>(c));
    }

	// Add checking here, if it fails, break program
	if (instructionMap.find(capital) != instructionMap.end()) {
		uint8_t code = instructionMap[capital];
		return code;
	} else {
		std::cerr << "Inputed not valid instruction: " << capital << std::endl;
		exit(EXIT_FAILURE);
		return 0x00;
	}
}