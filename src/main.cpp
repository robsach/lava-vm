#include "LavaAssembler.hpp"
#include "LavaVM.hpp"
#include <fstream>
#include <iostream>
#include <ostream>
#include <vector>

int main() {
    LavaVM vm;
    LavaAssembler assembler;
    std::vector<int32_t> myFirstProgram = {
        static_cast<int32_t>(LavaVM::Op::PSH), 5,  // Push 5
        static_cast<int32_t>(LavaVM::Op::PSH), 5,  // Push 5
        static_cast<int32_t>(LavaVM::Op::ADD),     // Add them (5+5=10)
        static_cast<int32_t>(LavaVM::Op::PSH), 3,  // Push 3
        static_cast<int32_t>(LavaVM::Op::MUL),     // Multiply (10*3=30)
        static_cast<int32_t>(LavaVM::Op::PRN),     // Print (30)
        static_cast<int32_t>(LavaVM::Op::HLT)      // Exit
    };

    // vm.loadProgram(myFirstProgram);
    // vm.loadFromFile("mySecondProgram.lava");
    // vm.loadFromFile("myThirdProgram.lava");

    std::ifstream file("myFourthProgram.lava");
    std::string contents((std::istreambuf_iterator<char>(file)),
                         std::istreambuf_iterator<char>());
    std::vector<int32_t> program = assembler.assemble(contents);
    if (program.empty()) {
        std::cerr << "Failed to assemble program." << std::endl;
        return 1;
    }

    vm.loadProgram(program);
    const bool isSuccess = vm.run();

    if (!isSuccess)
        vm.dumpStack();

    return 0;
}
