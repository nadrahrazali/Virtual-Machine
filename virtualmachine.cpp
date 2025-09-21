#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
using namespace std;

// Global variables
int counter; // program counter
int registers[7];  //array to store register values
int flags[4];  // array to store flags
int mem[64];  // array to simulate memory


// function to execute instructions
void runInstruction(string instruction)
{
    string opcode;
    string firstOperand;
    string secondOperand;

    // tokenize the instruction
    istringstream iss(instruction);

    iss >> opcode >> firstOperand >> secondOperand;

    //handle IN and OUT instructions
    if (opcode == "IN" || opcode == "OUT") {
        int rsrcNum = stoi(firstOperand.erase(0, 1));
        if (opcode == "IN") {
            int input = 0;
            cout << "Enter value: ";
            cin >> input;
            registers[rsrcNum] = input;
        }
        else if (opcode == "OUT") {
            cout << "Register " << rsrcNum << ": " << registers[rsrcNum] << endl;
        }
    }
    //Handle MOV instruction
    else if (opcode == "MOV") {
        if (firstOperand[0] == 'R') {  // Handle register to register, memory to register, and immediate to register moves
        int rdstNum = stoi(secondOperand.erase(0, 1));
            int rsrcNum = stoi(firstOperand.erase(0, 1));
            registers[rdstNum] = registers[rsrcNum];
        }
        else if (firstOperand[0] == '[') {
        int rdstNum = stoi(secondOperand.erase(0, 1));
            int rsrcNum = stoi(firstOperand.erase(0, 2));
            registers[rdstNum] = mem[registers[rsrcNum]];
        }
        else if (isdigit(firstOperand[0])) {
        int rdstNum = stoi(secondOperand.erase(0, 1));
            int input = stoi(firstOperand);
            registers[rdstNum] = input;
        }
    }
    // Handle arithmetic instructions (ADD, SUB, MUL, DIV)
    else if (opcode == "ADD" || opcode == "SUB" || opcode == "MUL" || opcode == "DIV") {
        int rsrcNum = 0;   // Perform arithmetic operations and update flags
        int rdstNum = 0;


        if (firstOperand[0] == 'R') {
            rsrcNum = stoi(firstOperand.erase(0, 1));
        }

        if (secondOperand[0] == 'R') {
            rdstNum = stoi(secondOperand.erase(0, 1));
        }

        int number = 0;
        if (opcode == "ADD") {
            number = registers[rsrcNum] + registers[rdstNum];
            if (number > 255) {
                flags[0] = 1;
                number = number - 256;
            } else if (number == 0) {
                flags[3] = 1;
            }
            registers[rdstNum] = number;
        } else if (opcode == "SUB") {
            number = registers[rsrcNum] - registers[rdstNum];
            if (number < 0) {
                flags[1] = 1;
                number = number + 256;
            } else if (number == 0) {
                flags[3] = 1;
            }
            registers[rdstNum] = number;
        } else if (opcode == "MUL") {
            number = registers[rsrcNum] * registers[rdstNum];
            if (number > 255) {
                flags[0] = 1;
                number = number - 256;
            } else if (number == 0) {
                flags[3] = 1;
            }
            registers[rdstNum] = number;
        } else if (opcode == "DIV") {
            if (rdstNum != 0) {
                number = registers[rsrcNum] / registers[rdstNum];
                if (number == 0) {
                    flags[3] = 1;
                }
                registers[rdstNum] = number;
            }
        }
    }
     // Handle INC and DEC instructions
    else if (opcode == "INC" || opcode == "DEC") {  // Increment or decrement a register
        if (opcode == "INC") {
            int rsrcNum = stoi(firstOperand.erase(0, 1));
            registers[rsrcNum] = registers[rsrcNum] + 1;
        } else if (opcode == "DEC") {
            int rsrcNum = stoi(firstOperand.erase(0, 1));
            registers[rsrcNum] = registers[rsrcNum] - 1;
        }
    }

     // Handle bitwise shift and rotation instructions (ROL, ROR, SHL, SHR)
    else if (opcode == "ROL" || opcode == "ROR" || opcode == "SHL" || opcode == "SHR") {
         // Perform bitwise shift or rotation operations
        int rsrcNum = stoi(firstOperand.erase(0, 1));

        int num = registers[rsrcNum];
        int arr[8];
        int index = 7;
        for (int i = 7; i >= 0; --i)
        {
            arr[i] = num & 1;
            num >>= 1;
        }

        if (opcode == "ROL") {
            int i = 0;
            int count = stoi(secondOperand);
            while (i < count) {
                int temp = arr[0];
                int j = 0;
                while (j < 7) {
                    arr[j] = arr[j + 1];
                    j++;
                }
                arr[7] = temp;
                i++;
            }
        } else if (opcode == "ROR") {
            int i = 0;
            int count = stoi(secondOperand);
            while (i < count) {
                int temp = arr[7];
                int j = 7;
                while (j > 0) {
                    arr[j] = arr[j - 1];
                    j--;
                }
                arr[0] = temp;
                i++;
            }
        } else if (opcode == "SHL") {
            int i = 0;
            int count = stoi(secondOperand);
            while (i < count) {
                int j = 0;
                while (j < 7) {
                    arr[j] = arr[j + 1];
                    j++;
                }
                arr[7] = 0;
                i++;
            }
        } else if (opcode == "SHR") {
            int i = 0;
            int count = stoi(secondOperand);
            while (i < count) {
                int j = 7;
                while (j > 0) {
                    arr[j] = arr[j - 1];
                    j--;
                }
                arr[0] = 0;
                i++;
            }
        }

        int tempNumber = 0;
        for (int i = 0; i < 8; ++i)
        {
            tempNumber = (tempNumber << 1) | arr[i];
        }

        registers[rsrcNum] = tempNumber;
    }
    // Handle LOAD and STORE instructions
    else if (opcode == "LOAD" || opcode == "STORE") {
        int addr = 0;
        int rsrcNum = stoi(firstOperand.erase(0, 1));

        if (opcode == "LOAD") {
            if (secondOperand[0] == '[') {
                int rdstNum = stoi(secondOperand.substr(1, secondOperand.size() - 2).erase(0, 1));
                addr = registers[rdstNum];
                } else if (secondOperand[0] == 'R') {
                    int rdstNum = stoi(secondOperand.erase(0, 1));
                    addr = registers[rdstNum];
                } else if (isdigit(secondOperand[0])) {
                    addr = stoi(secondOperand);
                }
            registers[rsrcNum] = mem[addr];

        } else if (opcode == "STORE") {
            if (secondOperand[0] == '[') {
            int rdstNum = stoi(secondOperand.substr(1, secondOperand.size() - 2).erase(0, 1));
            addr = registers[rdstNum];
        } else if (secondOperand[0] == 'R') {
            int rdstNum = stoi(secondOperand.erase(0, 1));
            addr = registers[rdstNum];
        } else if (isdigit(secondOperand[0])) {
            addr = stoi(secondOperand);
        }
            mem[addr] = registers[rsrcNum];
        }
    }
}
// Main function
int main()
{
    string instruction;
    ifstream file("virtualmachine.asm");
    // Initialize memory
    int i = 0;
    while(i < 64)
    {
        mem[i] = 0;
        i++;
    }
    // Read and execute instructions from the file
    if (file.is_open()) {
        for (string instruction; getline(file, instruction);) {
            runInstruction(instruction);
            counter++;
        }
        file.close();
    }

     // Display register values, flags, program counter, and memory contents
    cout << "Registers: ";
    for (unsigned int regs : registers) {
        cout << regs << " ";
    }

    cout << endl;
    cout << "Flags: ";
    for (unsigned int flag : flags) {
        cout << flag << " ";
    }

    cout << endl;
    cout << "PC: " << counter << endl;

    cout << "Memory: " << endl;
    int counter2 = 0;
    for (unsigned int toPrint : mem) {
        cout << toPrint << " ";
        counter2++;
        if (counter2 % 8 == 0) {
            cout << endl;
        }
    }
}
