#include <gtest/gtest.h>
#include "Vdut.h"  // Verilator-generated module

const uint32_t IMEM_BASE_ADDR = 0xBFC00000;

class InstrMemTest : public ::testing::Test {
protected:
    Vdut* dut = new Vdut;

    void TearDown() override {
        delete dut;
    }
};

//verify the correct instruction at the pc address is fetched
//and construct in accordance with little endianess
TEST_F(InstrMemTest, InstructionFetch1) {
    dut->pc_i = IMEM_BASE_ADDR;
    dut->eval();
    EXPECT_EQ(dut->instr_o, 0x010000EF);
}

//verify the correct instruction at the pc address is fetched
//and construct in accordance with little endianess
TEST_F(InstrMemTest, InstructionFetch2) {
    dut->pc_i = IMEM_BASE_ADDR + 12;
    dut->eval();
    EXPECT_EQ(dut->instr_o, 0xFFDFF06F);
}

int main(int argc, char **argv) {
    FILE *f = std::fopen("program.hex", "w");
    std::fputs("ef 00 00 01 ef 00 00 02 ef 00 00 05 6f f0 df ff\n", f);
    std::fclose(f);

    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}