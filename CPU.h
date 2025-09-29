#pragma once
// This struct, is for passing the different arrays that make up the machine to every instruction function
// For now just pointers to the memory and registers, for looping use the constants related to these
struct CPU {
	int* memory = nullptr;   
    int* registers = nullptr;	
};
