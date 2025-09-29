# Virtual-Machine

## 📖 Overview
This project implements a **virtual execution machine** capable of loading and executing programs written in a custom text format.  

The machine simulates a CPU, memory, and an instruction set. It supports modularized instruction handling, user commands for inspection (registers, memory, instructions), and program control.  

The main goal is to provide a clear structure for program execution, supporting future maintenance and extension.

---

## 🏗️ Project Structure

### **Line.h**
Defines the `Line` structure, which represents each instruction parsed from the source file:
```cpp
struct Line {
    unsigned int lineNumber;
    std::string instruction;
    int paramA;
    int paramB;
    int paramC;
    uint8_t opcode;
};
```
It stores the line number, the instruction, parameters, and its opcode.

---

### **CPU.h**
Defines the `CPU` structure, which contains pointers to memory and registers:
```cpp
struct CPU {
    int* memory = nullptr;
    int* registers = nullptr;
};
```
Used to share state between execution functions.

---

### **instructions.h / instructions.cpp**
- Implements the **instruction set** using a function pointer array (`instructionSet`) instead of a `switch`, improving modularity and maintainability.  
- Uses a map (`instructionMap`) to link instruction mnemonics to opcodes during file parsing.  
- Instructions return:
  - `0`: continue execution  
  - `1`: HALT reached  
  - `2`: Division by zero error  

---

### **Command.h**
Defines the `Command` structure to parse user input:
```cpp
struct Command {
    char cmd;
    int arg1;
    int arg2;
};
```
- The `getCommand()` function uses regex to extract command and arguments.

---

### **constants.h**
Holds machine constants:
```cpp
inline constexpr int INSTRUCCIONES_MAXIMO = 100;
inline constexpr int DATOS_MAXIMO = 100;
inline constexpr int NUMERO_REGISTROS = 8;
inline constexpr int PC_REGISTRO = 7;
inline constexpr int NUM_OPCODES = 256;
```

---

### **file.h / file.cpp**
Responsible for parsing executable files:
- Reads program lines using regex.  
- Ignores comments and validates instructions.  
- Converts each line into a `Line` object.  
- Associates opcodes using `instructionMap`.  
- Returns a sorted vector of instructions.

---

### **menu.h / menu.cpp**
Implements user commands:
- `print_menu` → Display help menu  
- `execute` → Run instructions (all or N lines)  
- `print_registers` → Show register contents  
- `print_memory` → Show memory contents (with base and count)  
- `printInstructions` → Show program instructions (with base and count)  
- `cleanUp` → Reset the virtual machine  

---

## ⚙️ Main Program (main.cpp)
- Accepts the executable filename as a command-line argument.  
- Supports a `trace` flag to print executed lines with parameters.  
- Initializes memory, registers, and loads instructions with `readFile()`.  
- Runs an interactive loop where the user inputs commands.

---

## ▶️ How to Build and Run

### On **Linux**
1. Install build tools (e.g., `build-essential` on Debian).  
2. Install **CMake**.  
3. From the project root (where `main.cpp` is located):
```bash
mkdir build
cd build
cmake ..
cmake --build .
```
4. Run the executable with:
```bash
./maquina ejemplo.cod
```

---

### On **Windows**
1. Install **MinGW** (supporting C++17).  
2. Install **CMake**.  
3. From the project root:
```bash
mkdir build
cd build
cmake -G "MinGW Makefiles" ..
mingw32-make
```
4. Run the executable with:
```bash
./maquina ejemplo.cod
```

---

## ✅ Example
```txt
> ./maquina ejemplo.cod
```
- Loads the program `ejemplo.cod`.  
- Executes instructions line by line.  
- User can inspect registers, memory, or continue execution using commands.  

---

## 📌 Notes
- Comments in the input program must not start with a line number.  
- The instruction map is only used during program loading, so performance is not critical.  
- Error codes during execution:
  - `0`: Normal execution
  - `1`: HALT reached
  - `2`: Division by zero  

---

## 📚 Future Improvements
- Expand instruction set.  
- Implement better error handling.  
- Add debugging commands and breakpoints.  
