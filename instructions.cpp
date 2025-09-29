#include <iostream>
#include "instructions.h"

InstrFn instructionSet[NUM_OPCODES] = {}; 
std::unordered_map<std::string, uint8_t> instructionMap;

void initInstructions(){
    instructionSet[0x00] = HALT;
    instructionMap["HALT"] = 0x00;

    instructionSet[0x01] = IN;
    instructionMap["IN"] = 0x01;

    instructionSet[0x02] = OUT;
    instructionMap["OUT"] = 0x02;

    instructionSet[0x03] = ADD;
    instructionMap["ADD"] = 0x03;

    instructionSet[0x04] = SUB;
    instructionMap["SUB"] = 0x04;

    instructionSet[0x05] = MUL;
    instructionMap["MUL"] = 0x05; 

    instructionSet[0x06] = DIV;
    instructionMap["DIV"] = 0x06;

    instructionSet[0x07] = LD;
    instructionMap["LD"] = 0x07; 

    instructionSet[0x08] = LDA;
    instructionMap["LDA"] = 0x08; 

    instructionSet[0x09] = LDC;
    instructionMap["LDC"] = 0x09;
    
    instructionSet[0x0A] = ST;
    instructionMap["ST"] = 0x0A; 

    instructionSet[0x0B] = JLT;
    instructionMap["JLT"] = 0x0B;

    instructionSet[0x0C] = JLE;
    instructionMap["JLE"] = 0x0C;

    instructionSet[0x0D] = JGE;
    instructionMap["JGE"] = 0x0D;

    instructionSet[0x0E] = JGT;
    instructionMap["JGT"] = 0x0E;

    instructionSet[0x0F] = JEQ;
    instructionMap["JEQ"] = 0x0F;

    instructionSet[0x10] = JNE;
    instructionMap["JNE"] = 0x10;


}

int calcular_a(CPU& cpu, Line& line){
    int a = line.paramB + cpu.registers[line.paramC];
    return a;
}


int OUT(CPU& cpu, Line& line){
    std::cout << cpu.registers[line.paramA] << std::endl;
    return 0;
}

int IN(CPU& cpu, Line& line){
    int ingresado;
    std::cout << "\nEnter an integer number :\t";
    std::cin >> ingresado;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    cpu.registers[line.paramA]=ingresado;
    std::cout << std::endl;
    return 0;
}

int LDA(CPU& cpu, Line& line){
    int a= calcular_a(cpu, line);
    cpu.registers[line.paramA] = a;
    return 0;
}
int LDC(CPU& cpu, Line& line){
    cpu.registers[line.paramA] = line.paramB;
    return 0;
}

int HALT(CPU& cpu, Line& line){
    std::cout << "\nEnd of Program \n";
    return 1;
}


int LD(CPU& cpu, Line& line){
    int a= calcular_a(cpu, line);
    cpu.registers[line.paramA]=cpu.memory[a];
    return 0;
}

int ST(CPU& cpu, Line& line){
    int a= calcular_a(cpu, line);
    cpu.memory[a]=cpu.registers[line.paramA];
    return 0;
}

int JLT(CPU& cpu, Line& line){
    int a= calcular_a(cpu, line);
    if (cpu.registers[line.paramA]<0){
        cpu.registers[PC_REGISTRO]=a;
    }
    return 0;
}

int JLE(CPU& cpu, Line& line){
    int a= calcular_a(cpu, line);
    if (cpu.registers[line.paramA]<=0){
        cpu.registers[PC_REGISTRO]=a;
    }
    return 0;
}

int JGE(CPU& cpu, Line& line){
    int a= calcular_a(cpu, line);
    if (cpu.registers[line.paramA]>=0){
        cpu.registers[PC_REGISTRO]=a;
    }
    return 0;
}

int JGT(CPU& cpu, Line& line){
    int a= calcular_a(cpu, line);
    if (cpu.registers[line.paramA]>0){
        cpu.registers[PC_REGISTRO]=a;
    }
    return 0;
}

int JEQ(CPU& cpu, Line& line){
    int a= calcular_a(cpu, line);
    if (cpu.registers[line.paramA]==0){
        cpu.registers[PC_REGISTRO]=a;
    }
    return 0;
}

int JNE(CPU& cpu, Line& line){
    int a= calcular_a(cpu, line);
    if (cpu.registers[line.paramA]!=0){
        cpu.registers[PC_REGISTRO]=a;
    }
    return 0;
}

//Instructions type Operations

int ADD(CPU& cpu, Line& line){
    cpu.registers[line.paramA]= cpu.registers[line.paramB] + cpu.registers[line.paramC];
    return 0;
}

int SUB(CPU& cpu, Line& line){
    cpu.registers[line.paramA]= cpu.registers[line.paramB] - cpu.registers[line.paramC];
    return 0;
}

int MUL(CPU& cpu, Line& line){
    cpu.registers[line.paramA]= cpu.registers[line.paramB] * cpu.registers[line.paramC];
    return 0;
}

int DIV(CPU& cpu, Line& line){
    if ( cpu.registers[line.paramC]!=0){
        cpu.registers[line.paramA]= cpu.registers[line.paramB] / cpu.registers[line.paramC];
        return 0;
    }
    std::cout << "\nError: you can't divide by 0\n";
    return 2;
}