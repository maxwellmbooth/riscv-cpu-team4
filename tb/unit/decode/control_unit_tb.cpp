#include <cstdint>

#include "gtest/gtest.h"
#include "Vdut.h"

class TestControlUnit : public ::testing::Test
{
    Vdut dut;

    void SetUp() override
    {
        dut.ins_input = 0;
        dut.zero = 0;
        dut.eval();
    }

    void TearDown() override
    {
        dut.final();
    }

protected:
    void decode(std::uint32_t instruction, std::uint8_t zero = 0)
    {
        dut.ins_input = instruction;
        dut.zero = zero;
        dut.eval();
    }

    void check(std::uint8_t imm_src,
            std::uint8_t alu_src,
            std::uint8_t alu_control,
            std::uint8_t reg_write,
            std::uint8_t mem_write,
            std::uint8_t result_src,
            std::uint8_t pc_src, 
            std::uint8_t load_ext = 2)
    {
        EXPECT_EQ(dut.imm_src, imm_src);
        EXPECT_EQ(dut.alu_src, alu_src);
        EXPECT_EQ(dut.alu_control, alu_control);
        EXPECT_EQ(dut.reg_write, reg_write);
        EXPECT_EQ(dut.mem_write, mem_write);
        EXPECT_EQ(dut.result_src, result_src);
        EXPECT_EQ(dut.pc_src, pc_src);
        EXPECT_EQ(dut.load_ext, load_ext);
    }
};

TEST_F(TestControlUnit, ADDTest)
{
    decode(0x002082b3u);  // add x5, x1, x2
    check(7, 0, 0, 1, 0, 0, 0);
}

TEST_F(TestControlUnit, ADDITest)
{
    decode(0x00830293u);  // addi x5, x6, 8
    check(0, 1, 0, 1, 0, 0, 0);

    decode(0xff830293u);  // addi x5, x6, -8
    check(0, 1, 0, 1, 0, 0, 0);
}

TEST_F(TestControlUnit, LUITest)
{
    decode(0x123452b7u);  // lui x5, 0x12345
    check(3, 1, 7, 1, 0, 0, 0);
}

TEST_F(TestControlUnit, BNETest)
{
    decode(0x00209463u, 0);  // bne x1, x2, +8 (taken)
    check(2, 0, 1, 0, 0, 0, 1);

    decode(0x00209463u, 1);  // bne x1, x2, +8 (not taken)
    check(2, 0, 1, 0, 0, 0, 0);
}

TEST_F(TestControlUnit, LBTest)
{
    decode(0x00408283u); // lb x5, 4(x1)
    check(0, 1, 0, 1, 0, 1, 0, 0b000);
}

TEST_F(TestControlUnit, LHTest)
{
    decode(0x00409283u); // lh x5, 4(x1)
    check(0, 1, 0, 1, 0, 1, 0, 0b001);
}

TEST_F(TestControlUnit, LWTest)
{
    decode(0x0040a283u); // lw x5, 4(x1)
    check(0, 1, 0, 1, 0, 1, 0, 0b010);
}

TEST_F(TestControlUnit, LBUTest)
{
    decode(0x0040c283u); // lbu x5, 4(x1)
    check(0, 1, 0, 1, 0, 1, 0, 0b100);
}

TEST_F(TestControlUnit, LHUTest)
{
    decode(0x0040d283u); // lhu x5, 4(x1)
    check(0, 1, 0, 1, 0, 1, 0, 0b101);
}

TEST_F(TestControlUnit, SBTest)
{
    decode(0x00508223u);  // sb x5, 4(x1)
    check(1, 1, 0, 0, 1, 0, 0);
}

TEST_F(TestControlUnit, JALTest)
{
    decode(0x008000efu);  // jal ra, +8
    check(4, 0, 0, 1, 0, 2, 1);
}

TEST_F(TestControlUnit, JALRTest)
{
    decode(0x00008067u);  // jalr x0, 0(x1) (ret)
    check(0, 1, 0, 1, 0, 2, 2);
}

TEST_F(TestControlUnit, DefaultTest)
{
    decode(0x00000000u);  // Invalid opcode
    check(7, 0, 0, 0, 0, 0, 0);
}

TEST_F(TestControlUnit, UnsupportedInstructionTest)
{
    decode(0x402082b3u);  // sub x5, x1, x2
    check(7, 0, 0, 0, 0, 0, 0);

    decode(0x00208463u);  // beq x1, x2, +8
    check(7, 0, 0, 0, 0, 0, 0);
}

TEST_F(TestControlUnit, InstructionChangeTest)
{
    decode(0x00508223u);  // SB
    check(1, 1, 0, 0, 1, 0, 0);

    decode(0x002082b3u);  // ADD
    check(7, 0, 0, 1, 0, 0, 0);

    decode(0x00008067u);  // JALR
    check(0, 1, 0, 1, 0, 2, 2);

    decode(0x002082b3u);  // ADD
    check(7, 0, 0, 1, 0, 0, 0);
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}