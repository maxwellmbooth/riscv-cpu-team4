#include <gtest/gtest.h>
#include <cstdint>
#include "Vdut.h"

// ALU operation encodings from riscv_pkg
constexpr uint8_t ALU_INVALID = 0;
constexpr uint8_t ALU_ADD = 1;
constexpr uint8_t ALU_SUB = 2;
constexpr uint8_t ALU_SLT = 3;
constexpr uint8_t ALU_SLTU = 4;
constexpr uint8_t ALU_SLL = 5;
constexpr uint8_t ALU_SRL = 6;
constexpr uint8_t ALU_SRA = 7;
constexpr uint8_t ALU_OR = 8;
constexpr uint8_t ALU_XOR = 9;
constexpr uint8_t ALU_AND = 10;

class TestALU : public ::testing::Test {
private:
    Vdut dut;

protected:
    void SetUp() override {
        dut.a_i = 0;
        dut.b_i = 0;
        dut.op_i = ALU_INVALID;
        dut.eval();
    }

    void TearDown() override {
        dut.final();
    }

    uint32_t execute(uint8_t op, uint32_t a, uint32_t b) {
        dut.op_i = op;
        dut.a_i = a;
        dut.b_i = b;
        dut.eval();

        return dut.res_o;
    }

    void check_flags(bool eq, bool lt, bool ltu) {
        EXPECT_EQ(dut.eq_o, eq);
        EXPECT_EQ(dut.lt_o, lt);
        EXPECT_EQ(dut.ltu_o, ltu);
    }
};

// Addition
TEST_F(TestALU, AddTest) {
    EXPECT_EQ(execute(ALU_ADD, 5, 3), 8u);
}

// Addition overflow
TEST_F(TestALU, AddOverflowTest) {
    EXPECT_EQ(execute(ALU_ADD, 0xffffffffu, 1), 0u);
}

// Subtraction
TEST_F(TestALU, SubTest) {
    EXPECT_EQ(execute(ALU_SUB, 10, 3), 7u);
    EXPECT_EQ(execute(ALU_SUB, 3, 5), 0xfffffffeu);
}

// Signed less than
TEST_F(TestALU, SLTTest) {
    EXPECT_EQ(execute(ALU_SLT, 3, 5), 1u);
    EXPECT_EQ(execute(ALU_SLT, 5, 3), 0u);
    EXPECT_EQ(execute(ALU_SLT, 0xffffffffu, 1), 1u);
}

// Unsigned less than
TEST_F(TestALU, SLTUTest) {
    EXPECT_EQ(execute(ALU_SLTU, 3, 5), 1u);
    EXPECT_EQ(execute(ALU_SLTU, 0xffffffffu, 1), 0u);
}

// Logical left shift
TEST_F(TestALU, SLLTest) {
    EXPECT_EQ(execute(ALU_SLL, 1, 4), 16u);
    EXPECT_EQ(execute(ALU_SLL, 1, 31), 0x80000000u);
}

// Logical right shift
TEST_F(TestALU, SRLTest) {
    EXPECT_EQ(execute(ALU_SRL, 16, 2), 4u);
    EXPECT_EQ(execute(ALU_SRL, 0x80000000u, 1),
              0x40000000u);
}

// Arithmetic right shift
TEST_F(TestALU, SRATest) {
    EXPECT_EQ(execute(ALU_SRA, 16, 2), 4u);
    EXPECT_EQ(execute(ALU_SRA, 0x80000000u, 1),
              0xc0000000u);
}

// Only lowest five shift bits are used
TEST_F(TestALU, ShiftMaskTest) {
    EXPECT_EQ(execute(ALU_SLL, 1, 32), 1u);
    EXPECT_EQ(execute(ALU_SRL, 16, 34), 4u);
}

// Bitwise OR
TEST_F(TestALU, ORTest) {
    EXPECT_EQ(execute(ALU_OR, 0b1100, 0b1010),
              0b1110u);
}

// Bitwise XOR
TEST_F(TestALU, XORTest) {
    EXPECT_EQ(execute(ALU_XOR, 0b1100, 0b1010),
              0b0110u);
}

// Bitwise AND
TEST_F(TestALU, ANDTest) {
    EXPECT_EQ(execute(ALU_AND, 0b1100, 0b1010),
              0b1000u);
}

// Equal operands
TEST_F(TestALU, EqualityFlagTest) {
    execute(ALU_ADD, 5, 5);
    check_flags(true, false, false);
}

// Less than operands
TEST_F(TestALU, LessThanFlagTest) {
    execute(ALU_ADD, 3, 5);
    check_flags(false, true, true);
}

// Greater than operands
TEST_F(TestALU, GreaterThanFlagTest) {
    execute(ALU_ADD, 5, 3);
    check_flags(false, false, false);
}

// Signed and unsigned comparisons differ
TEST_F(TestALU, SignedComparisonTest) {
    execute(ALU_ADD, 0xffffffffu, 1);
    check_flags(false, true, false);
}

// Flags independent of selected operation
TEST_F(TestALU, IndependentFlagsTest) {
    execute(ALU_ADD, 3, 5);
    check_flags(false, true, true);

    execute(ALU_AND, 3, 5);
    check_flags(false, true, true);

    execute(ALU_SUB, 3, 5);
    check_flags(false, true, true);
}

// Invalid operation
TEST_F(TestALU, InvalidTest) {
    EXPECT_EQ(execute(ALU_INVALID, 5, 3), 0u);
    EXPECT_EQ(execute(15, 5, 3), 0u);
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}