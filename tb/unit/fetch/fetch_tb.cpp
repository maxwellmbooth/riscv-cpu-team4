#include <gtest/gtest.h>
#include "Vdut.h"  // Verilator-generated module

const uint32_t IMEM_BASE_ADDR = 0xBFC00000;
const uint32_t IMEM_MAX_ADDR = 0XBFC00FFF;
const uint32_t MAX_VALID_PC = IMEM_MAX_ADDR - 3;

class FetchTest : public ::testing::Test {
protected:
    Vdut* dut = new Vdut;

    void SetUp() override {
        dut->clk_i = 0;
        dut->rst_i = 0;
        dut->redirect_i = 0;
        dut->eval();

        dut->rst_i = 1;
        dut->eval();

        dut->rst_i = 0;
    }

    void TearDown() override {
        delete dut;
    }

    void tick() {
        for (int clk = 0; clk < 2; ++clk) {
            dut->eval();
            dut->clk_i = !dut->clk_i;
        }
    }
};

//verify pc starts at the defined reset address (asynchrous)
TEST_F(FetchTest, InitialResetBehaviour) {
    EXPECT_EQ(dut->pc_o, IMEM_BASE_ADDR);
}

//verify the correct initial instruction 
//in program.hex is fetched
TEST_F(FetchTest, InitialInstructionFetch) {
    EXPECT_EQ(dut->instr_o, 0x010000EF);
}

//verify the correct instruction at the pc address 
//in program.hex is fetched
TEST_F(FetchTest, InstructionFetch) {
    tick();
    EXPECT_EQ(dut->instr_o, 0x020000EF);
}

//verify pc resets to the defined reset address
TEST_F(FetchTest, ResetBehaviour) {
    tick();
    dut->rst_i = 1;
    dut->eval();

    EXPECT_EQ(dut->pc_o, IMEM_BASE_ADDR);
}

//verify asynchronous reset takes priority over pc_next
TEST_F(FetchTest, ResetPriority) {
    dut->eval();
    dut->clk_i = !dut->clk_i;
    dut->rst_i = 1;
    dut->eval();

    EXPECT_EQ(dut->pc_o, IMEM_BASE_ADDR);
}

//verify pc_next increments pc by 4 for sequential instructions
//(when redirect signal is low)
TEST_F(FetchTest, Sequential) {
    uint32_t prev_pc_plus4 = dut->pc_plus4_o;
    tick();

    EXPECT_EQ(dut->pc_o, prev_pc_plus4);
}

//verify pc_next selects the branch target when
//redirect signal is high
TEST_F(FetchTest, Redirection) {
    dut->redirect_i = 1;
    dut->branch_addr_i = MAX_VALID_PC;
    tick();

    EXPECT_EQ(dut->pc_o, MAX_VALID_PC);
}

//verify an invalid instruction address is detected
//(outside of allocated instruction memory)
//and pc doesn't update to the invalid address
TEST_F(FetchTest, OutOfBounds) {
    dut->redirect_i = 1;
    dut->branch_addr_i = MAX_VALID_PC;
    tick();

    ASSERT_EQ(dut->pc_plus4_o, IMEM_MAX_ADDR + 1);
    
    dut->redirect_i = 0;
    tick();

    EXPECT_NE(dut->pc_o, IMEM_MAX_ADDR + 1);
    EXPECT_EQ(dut->instr_valid_o, 0);
}

//verify an invalid instruction address is detected
//(misaligned byte addressing)
//and pc doesn't update to the invalid address
TEST_F(FetchTest, ByteAlignment) {
    dut->redirect_i = 1;
    dut->branch_addr_i = IMEM_MAX_ADDR;
    dut->eval();

    tick();
    EXPECT_NE(dut->pc_o, IMEM_MAX_ADDR);
    EXPECT_EQ(dut->instr_valid_o, 0);
}

int main(int argc, char **argv) {
    FILE *f = std::fopen("program.hex", "w");
    std::fputs("ef 00 00 01 ef 00 00 02 ef 00 00 05 6f f0 df ff\n", f);
    std::fclose(f);

    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}