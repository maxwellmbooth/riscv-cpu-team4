#include <cstdint>

#include "gtest/gtest.h"
#include "Vdut.h"

// Immediate formats
constexpr uint8_t IMM_I    = 0;
constexpr uint8_t IMM_S    = 1;
constexpr uint8_t IMM_B    = 2;
constexpr uint8_t IMM_U    = 3;
constexpr uint8_t IMM_J    = 4;
constexpr uint8_t IMM_NONE = 7;

// ALU operations
constexpr uint8_t ALU_ADD = 1;
constexpr uint8_t ALU_SUB = 2;

// ALU A selection
constexpr uint8_t ALU_A_SEL_RS1 = 0;
constexpr uint8_t ALU_A_SEL_PC  = 1;

// ALU B selection
constexpr uint8_t ALU_B_SEL_RS2 = 0;
constexpr uint8_t ALU_B_SEL_IMM = 1;

// Writeback selection
constexpr uint8_t RD_SEL_ALU = 0;
constexpr uint8_t RD_SEL_IMM = 1;
constexpr uint8_t RD_SEL_MEM = 2;
constexpr uint8_t RD_SEL_PC  = 3;

// Load operations
constexpr uint8_t LOAD_INVALID = 0;
constexpr uint8_t LOAD_BYTE    = 1;
constexpr uint8_t LOAD_BYTEU   = 2;
constexpr uint8_t LOAD_HALF    = 3;
constexpr uint8_t LOAD_HALFU   = 4;
constexpr uint8_t LOAD_WORD    = 5;

// Branch operations
constexpr uint8_t BRANCH_INVALID = 0;
constexpr uint8_t BNE  = 2;
constexpr uint8_t JAL  = 7;
constexpr uint8_t JALR = 8;


class TestControlUnit : public ::testing::Test
{
    Vdut dut;

    void SetUp() override
    {
        dut.ins_input = 0;
    }

    void TearDown() override
    {
        dut.final();
    }

protected:

    void decode(std::uint32_t instruction)
    {
        dut.ins_input = instruction;
        dut.eval();
    }

    void check(std::uint8_t imm_src,
               std::uint8_t alu_src,
               std::uint8_t alu_control,
               std::uint8_t reg_write,
               std::uint8_t mem_write,
               std::uint8_t result_src,
               std::uint8_t alu_src_a = ALU_A_SEL_RS1,
               std::uint8_t load_ext = LOAD_INVALID,
               std::uint8_t branch_op = BRANCH_INVALID)
    {
        EXPECT_EQ(dut.imm_src, imm_src);
        EXPECT_EQ(dut.alu_src, alu_src);
        EXPECT_EQ(dut.alu_control, alu_control);
        EXPECT_EQ(dut.reg_write, reg_write);
        EXPECT_EQ(dut.mem_write, mem_write);
        EXPECT_EQ(dut.result_src, result_src);
        EXPECT_EQ(dut.alu_src_a, alu_src_a);
        EXPECT_EQ(dut.load_ext, load_ext);
        EXPECT_EQ(dut.branch_op, branch_op);
    }
};


TEST_F(TestControlUnit, ADDTest)
{
    decode(0x002082B3u); // add x5, x1, x2

    check(IMM_NONE, ALU_B_SEL_RS2, ALU_ADD,
          1, 0, RD_SEL_ALU);
}


TEST_F(TestControlUnit, ADDITest)
{
    decode(0x00408293u); // addi x5, x1, 4

    check(IMM_I, ALU_B_SEL_IMM, ALU_ADD,
          1, 0, RD_SEL_ALU);
}


TEST_F(TestControlUnit, LUITest)
{
    decode(0x123452B7u); // lui x5, 0x12345

    check(IMM_U, ALU_B_SEL_RS2, ALU_ADD,
          1, 0, RD_SEL_IMM);
}


TEST_F(TestControlUnit, AUIPCTest)
{
    decode(0x12345297u); // auipc x5, 0x12345

    check(IMM_U, ALU_B_SEL_IMM, ALU_ADD,
          1, 0, RD_SEL_ALU, ALU_A_SEL_PC);
}


TEST_F(TestControlUnit, BNETest)
{
    decode(0x00209463u); // bne x1, x2, 8

    check(IMM_B, ALU_B_SEL_RS2, ALU_SUB,
          0, 0, RD_SEL_ALU, ALU_A_SEL_RS1,
          LOAD_INVALID, BNE);
}


TEST_F(TestControlUnit, LBTest)
{
    decode(0x00408283u); // lb x5, 4(x1)

    check(IMM_I, ALU_B_SEL_IMM, ALU_ADD,
          1, 0, RD_SEL_MEM, ALU_A_SEL_RS1,
          LOAD_BYTE);
}


TEST_F(TestControlUnit, LHTest)
{
    decode(0x00409283u); // lh x5, 4(x1)

    check(IMM_I, ALU_B_SEL_IMM, ALU_ADD,
          1, 0, RD_SEL_MEM, ALU_A_SEL_RS1,
          LOAD_HALF);
}


TEST_F(TestControlUnit, LWTest)
{
    decode(0x0040A283u); // lw x5, 4(x1)

    check(IMM_I, ALU_B_SEL_IMM, ALU_ADD,
          1, 0, RD_SEL_MEM, ALU_A_SEL_RS1,
          LOAD_WORD);
}


TEST_F(TestControlUnit, LBUTest)
{
    decode(0x0040C283u); // lbu x5, 4(x1)

    check(IMM_I, ALU_B_SEL_IMM, ALU_ADD,
          1, 0, RD_SEL_MEM, ALU_A_SEL_RS1,
          LOAD_BYTEU);
}


TEST_F(TestControlUnit, LHUTest)
{
    decode(0x0040D283u); // lhu x5, 4(x1)

    check(IMM_I, ALU_B_SEL_IMM, ALU_ADD,
          1, 0, RD_SEL_MEM, ALU_A_SEL_RS1,
          LOAD_HALFU);
}


TEST_F(TestControlUnit, SBTest)
{
    decode(0x00208223u); // sb x2, 4(x1)

    check(IMM_S, ALU_B_SEL_IMM, ALU_ADD,
          0, 1, RD_SEL_ALU);
}


TEST_F(TestControlUnit, JALTest)
{
    decode(0x008002EFu); // jal x5, 8

    check(IMM_J, ALU_B_SEL_IMM, ALU_ADD,
          1, 0, RD_SEL_PC, ALU_A_SEL_PC,
          LOAD_INVALID, JAL);
}


TEST_F(TestControlUnit, JALRTest)
{
    decode(0x004082E7u); // jalr x5, 4(x1)

    check(IMM_I, ALU_B_SEL_IMM, ALU_ADD,
          1, 0, RD_SEL_PC, ALU_A_SEL_RS1,
          LOAD_INVALID, JALR);
}


TEST_F(TestControlUnit, DefaultTest)
{
    decode(0x00000000u); // Invalid instruction

    check(IMM_NONE, ALU_B_SEL_RS2, ALU_ADD,
          0, 0, RD_SEL_ALU);
}


TEST_F(TestControlUnit, UnsupportedInstructionTest)
{
    decode(0x402082B3u); // sub x5, x1, x2

    check(IMM_NONE, ALU_B_SEL_RS2, ALU_ADD,
          0, 0, RD_SEL_ALU);
}


TEST_F(TestControlUnit, InstructionChangeTest)
{
    decode(0x0040C283u); // lbu x5, 4(x1)

    check(IMM_I, ALU_B_SEL_IMM, ALU_ADD,
          1, 0, RD_SEL_MEM, ALU_A_SEL_RS1,
          LOAD_BYTEU);

    decode(0x008002EFu); // jal x5, 8

    check(IMM_J, ALU_B_SEL_IMM, ALU_ADD,
          1, 0, RD_SEL_PC, ALU_A_SEL_PC,
          LOAD_INVALID, JAL);

    decode(0x002082B3u); // add x5, x1, x2

    check(IMM_NONE, ALU_B_SEL_RS2, ALU_ADD,
          1, 0, RD_SEL_ALU);
}


int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}