#include <gtest/gtest.h>
#include <cstdint>
#include "Vdut.h"

// Branch operation encodings from riscv_pkg
constexpr uint8_t BRANCH_INVALID = 0;
constexpr uint8_t BEQ = 1;
constexpr uint8_t BNE = 2;
constexpr uint8_t BLT = 3;
constexpr uint8_t BGE = 4;
constexpr uint8_t BLTU = 5;
constexpr uint8_t BGEU = 6;
constexpr uint8_t JAL = 7;
constexpr uint8_t JALR = 8;

class TestBranchUnit : public ::testing::Test {
private:
    Vdut dut;

protected:
    void SetUp() override {
        dut.branch_op_i = BRANCH_INVALID;
        dut.alu_eq_i = 0;
        dut.alu_lt_i = 0;
        dut.alu_ltu_i = 0;
        dut.pc_i = 0;
        dut.imm_i = 0;
        dut.alu_res_i = 0;
        dut.eval();
    }

    void TearDown() override {
        dut.final();
    }

    void execute(
        uint8_t op,
        bool eq,
        bool lt,
        bool ltu,
        uint32_t pc,
        uint32_t imm,
        uint32_t alu_res = 0
    ) {
        dut.branch_op_i = op;
        dut.alu_eq_i = eq;
        dut.alu_lt_i = lt;
        dut.alu_ltu_i = ltu;
        dut.pc_i = pc;
        dut.imm_i = imm;
        dut.alu_res_i = alu_res;
        dut.eval();
    }

    void check(bool expected_valid,
               uint32_t expected_target) {

        uint64_t redirect = dut.pc_redirect_o;

        bool valid = (redirect >> 32) & 1u;

        uint32_t target =
            static_cast<uint32_t>(redirect);

        EXPECT_EQ(valid, expected_valid);
        EXPECT_EQ(target, expected_target);
    }
};

// Branch if equal
TEST_F(TestBranchUnit, BEQTest) {
    execute(BEQ, true, false, false, 100, 16);
    check(true, 116);

    execute(BEQ, false, true, true, 100, 16);
    check(false, 116);
}

// Branch if not equal
TEST_F(TestBranchUnit, BNETest) {
    execute(BNE, false, true, true, 100, 16);
    check(true, 116);

    execute(BNE, true, false, false, 100, 16);
    check(false, 116);
}

// Signed less than
TEST_F(TestBranchUnit, BLTTest) {
    execute(BLT, false, true, false, 100, 16);
    check(true, 116);

    execute(BLT, false, false, true, 100, 16);
    check(false, 116);
}

// Signed greater than or equal
TEST_F(TestBranchUnit, BGETest) {
    execute(BGE, false, false, true, 100, 16);
    check(true, 116);

    execute(BGE, false, true, false, 100, 16);
    check(false, 116);

    execute(BGE, true, false, false, 100, 16);
    check(true, 116);
}

// Unsigned less than
TEST_F(TestBranchUnit, BLTUTest) {
    execute(BLTU, false, false, true, 100, 16);
    check(true, 116);

    execute(BLTU, false, true, false, 100, 16);
    check(false, 116);
}

// Unsigned greater than or equal
TEST_F(TestBranchUnit, BGEUTest) {
    execute(BGEU, false, true, false, 100, 16);
    check(true, 116);

    execute(BGEU, false, false, true, 100, 16);
    check(false, 116);

    execute(BGEU, true, false, false, 100, 16);
    check(true, 116);
}

// Backward branch
TEST_F(TestBranchUnit, NegativeImmediateTest) {
    execute(BNE, false, true, true,
            100, 0xfffffff8u);

    check(true, 92);
}

// Jump and link
TEST_F(TestBranchUnit, JALTest) {
    execute(JAL, false, false, false,
            100, 16, 116);

    check(true, 116);
}

// Jump and link register
TEST_F(TestBranchUnit, JALRTest) {
    execute(JALR, false, false, false,
            100, 0, 200);

    check(true, 200);
}

// JALR must clear the lowest bit
TEST_F(TestBranchUnit, JALRAlignmentTest) {
    execute(JALR, false, false, false,
            100, 0, 201);

    check(true, 200);
}

// No branch instruction
TEST_F(TestBranchUnit, InvalidTest) {
    execute(BRANCH_INVALID, true, true, true,
            100, 16, 200);

    check(false, 0);

    execute(15, true, true, true,
            100, 16, 200);

    check(false, 0);
}

// Ensure previous redirect is cleared
TEST_F(TestBranchUnit, InstructionChangeTest) {
    execute(JAL, false, false, false,
            100, 16, 116);

    check(true, 116);

    execute(BRANCH_INVALID, false, false, false,
            100, 0);

    check(false, 0);
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}