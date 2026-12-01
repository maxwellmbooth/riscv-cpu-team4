#include <gtest/gtest.h>
#include "Vfetch.h"  // Verilator-generated module

class FetchTest : public ::testing::Test {
protected:
    Vfetch* dut = new Vfetch;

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
    EXPECT_EQ(dut->pc_o, 0xBFC00000);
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

    EXPECT_EQ(dut->pc_o, 0xBFC00000);
}

//verify asynchronous reset takes priority over pc_next
TEST_F(FetchTest, ResetPriority) {
    dut->eval();
    dut->clk_i = !dut->clk_i;
    dut->rst_i = 1;
    dut->eval();

    EXPECT_EQ(dut->pc_o, 0xBFC00000);
}

//verify pc_next increments pc by 4 for sequential instructions
//(when redirect signal is low)
TEST_F(FetchTest, Sequential) {
    uint32_t prev_pc_incr = dut->pc_incr_o;
    tick();

    EXPECT_EQ(dut->pc_o, prev_pc_incr);
}

//verify pc_next selects the branch target when
//redirect signal is high
TEST_F(FetchTest, Redirection) {
    dut->redirect_i = 1;
    dut->branch_addr_i = 0xBFC00FFC;
    tick();

    EXPECT_EQ(dut->pc_o, 0xBFC00FFC);
}

//verify an invalid instruction address is detected
//(outside of allocated instruction memory)
//and pc doesn't update to the invalid address
TEST_F(FetchTest, OutOfBounds) {
    dut->redirect_i = 1;
    dut->branch_addr_i = 0xBFC00FFC;
    tick();

    ASSERT_EQ(dut->pc_incr_o, 0xBFC01000);
    
    dut->redirect_i = 0;
    tick();

    EXPECT_NE(dut->pc_o, 0xBFC01000);
    EXPECT_EQ(dut->instr_valid_o, 0);
}

//verify an invalid instruction address is detected
//(misaligned byte addressing)
//and pc doesn't update to the invalid address
TEST_F(FetchTest, ByteAlignment) {
    dut->redirect_i = 1;
    dut->branch_addr_i = 0xBFC00FFF;
    dut->eval();

    tick();
    EXPECT_NE(dut->pc_o, 0xBFC00FFF);
    EXPECT_EQ(dut->instr_valid_o, 0);
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}