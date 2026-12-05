#include <gtest/gtest.h>
#include "Vdut.h"  // Verilator-generated module

const uint32_t IMEM_BASE_ADDR = 0xBFC00000;
const uint32_t IMEM_MAX_ADDR = 0XBFC00FFF;

class PCTest : public ::testing::Test {
protected:
    Vdut* dut = new Vdut;

    void SetUp() override {
        dut->clk_i = 0;
        dut->rst_i = 0;
        dut->pc_next_valid_i = 1;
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
TEST_F(PCTest, InitialResetBehaviour) {
    EXPECT_EQ(dut->pc_o, IMEM_BASE_ADDR);
}

//verify pc correctly updates to pc_next on rising clock edge
TEST_F(PCTest, PCNext) {
    dut->pc_next_i = IMEM_BASE_ADDR + 8;
    tick();
    EXPECT_EQ(dut->pc_o, IMEM_BASE_ADDR + 8);
}

//verify asynchronous reset takes priority over pc_next
TEST_F(PCTest, ResetPriority) {
    dut->pc_next_i = IMEM_BASE_ADDR + 8;
    dut->eval();
    dut->clk_i = !dut->clk_i;
    dut->rst_i = 1;
    dut->eval();

    EXPECT_EQ(dut->pc_o, IMEM_BASE_ADDR);
}

//verify an invalid pc_next doesn't update pc on rising clock edge
//and pc_valid_o is set low 
TEST_F(PCTest, InvalidPCNext) {
    dut->pc_next_i = IMEM_MAX_ADDR + 1;
    dut->pc_next_valid_i = 0;
    tick();

    EXPECT_NE(dut->pc_o, IMEM_MAX_ADDR + 1);
    EXPECT_EQ(dut->pc_valid_o, 0);
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}