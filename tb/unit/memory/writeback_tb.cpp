//does writeback pick the right value for the register file
//no clock so set inputs and call eval()
//each input gets a different value so if the wrong one is picked you can see which
//1. rd_sel 0 picks the alu result
//2. rd_sel 1 picks the immediate (lui)
//3. rd_sel 2 picks the loaded data
//4. rd_sel 3 picks pc + 4 (jal/jalr)

#include <cstdint>
#include <cstdio>

#include "gtest/gtest.h"
#include "Vdut.h"

using namespace std;

//enum values from the package, must match core_pkg if it changes
const uint8_t RD_SEL_ALU = 0;
const uint8_t RD_SEL_IMM = 1;
const uint8_t RD_SEL_MEM = 2;
const uint8_t RD_SEL_PC  = 3;

class WritebackTestbench : public ::testing:: Test
{
protected:
    Vdut dut;

    void SetUp() override
    {
        dut.rd_sel_i = 0;
        dut.alu_result_i = 0x11111111u;
        dut.imm_i = 0x22222222u;
        dut.load_data_i = 0x33333333u;
        dut.pc_plus4_i = 0x44444444u;
        dut.eval();
        // output: rd_data_o
    }

    void TearDown() override
    {
        dut.final();
    }


    uint32_t select(uint32_t sel){
        dut.rd_sel_i = sel;
        dut.eval();
        return dut.rd_data_o;
    }
};


//alu result for add, addi etc

TEST_F(WritebackTestbench, SelectsAlu){
    EXPECT_EQ(select(RD_SEL_ALU), 0x11111111u);
}


//immediate for lui

TEST_F(WritebackTestbench, SelectsImm ){
    EXPECT_EQ(select(RD_SEL_IMM), 0x22222222u);

}

//loaded data for lbu, lw etc

TEST_F(WritebackTestbench, SelectsMem){
    EXPECT_EQ(select(RD_SEL_MEM), 0x33333333u);

}

//pc + 4 for jal/jalr (return address)

TEST_F(WritebackTestbench, SelectsPc)
{
    EXPECT_EQ(select(RD_SEL_PC), 0x44444444u);
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}