#include "verilated.h"
#include "verilated_vcd_c.h"
#include "Vdut.h"
#include <iostream>

#define MAX_SIM_CYC 3

int main(int argc, char **argv) {

    Verilated::commandArgs(argc, argv);

    // Initialise processor
    Vdut* top = new Vdut;

    // Initialise trace
    Verilated::traceEverOn(true);
    VerilatedVcdC* tfp = new VerilatedVcdC;

    top->trace(tfp, 99);
    tfp->open("single_cycle.vcd");

    int time = 0;

    // Reset processor
    top->clk = 0;
    top->rst = 1;
    top->trigger = 0;
    top->eval();
    tfp->dump(time++);

    top->clk = 1;
    top->eval();
    tfp->dump(time++);

    top->clk = 0;
    top->rst = 0;
    top->eval();
    tfp->dump(time++);

    // Run simulation
    for (int simcyc = 0; simcyc < MAX_SIM_CYC; simcyc++) {

        for (int tick = 0; tick < 2; tick++) {
            top->clk = !top->clk;
            top->eval();
            tfp->dump(time++);
        }

        std::cout << "Cycle: " << simcyc + 1
                  << " a0: " << top->a0
                  << std::endl;
    }

    bool passed = (top->a0 == 15);

    if (passed)
        std::cout << "Test passed" << std::endl;
    else
        std::cout << "Test failed" << std::endl;

    top->final();
    tfp->close();

    delete tfp;
    delete top;

    return passed ? 0 : 1;
}