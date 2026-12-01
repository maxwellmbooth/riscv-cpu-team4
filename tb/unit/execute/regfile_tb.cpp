#include <gtest/gtest.h>
#include <cstdint>
#include "Vdut.h"

class TestRegFile : public ::testing::Test {
private:
    Vdut dut;

protected:
    void SetUp() override {
        dut.clk_i = 0;
        dut.rst_i = 0;
        dut.rs1_addr_i = 0;
        dut.rs2_addr_i = 0;
        dut.rd_addr_i = 0;
        dut.rd_data_i = 0;
        dut.rd_we_i = 0;
        dut.eval();

        reset();
    }

    void TearDown() override {
        dut.final();
    }

    void tick() {
        dut.clk_i = 0;
        dut.eval();

        dut.clk_i = 1;
        dut.eval();

        dut.clk_i = 0;
        dut.eval();
    }

    void reset() {
        dut.rst_i = 1;
        dut.eval();

        tick();

        dut.rst_i = 0;
        dut.eval();
    }

    void write(uint8_t addr,
               uint32_t data,
               bool enable = true) {

        dut.rd_addr_i = addr;
        dut.rd_data_i = data;
        dut.rd_we_i = enable;

        tick();

        dut.rd_we_i = 0;
        dut.eval();
    }

    uint32_t read_rs1(uint8_t addr) {
        dut.rs1_addr_i = addr;
        dut.eval();

        return dut.rs1_data_o;
    }

    uint32_t read_rs2(uint8_t addr) {
        dut.rs2_addr_i = addr;
        dut.eval();

        return dut.rs2_data_o;
    }

    void check_clocked_write() {
        write(5, 10);

        // Prepare new value without rising edge
        dut.clk_i = 0;
        dut.rd_addr_i = 5;
        dut.rd_data_i = 20;
        dut.rd_we_i = 1;
        dut.eval();

        EXPECT_EQ(read_rs1(5), 10u);

        // Rising edge commits the write
        dut.clk_i = 1;
        dut.eval();

        EXPECT_EQ(read_rs1(5), 20u);

        // Change input while clock remains high
        dut.rd_data_i = 30;
        dut.eval();

        EXPECT_EQ(read_rs1(5), 20u);

        // Falling edge must not commit the write
        dut.clk_i = 0;
        dut.eval();

        EXPECT_EQ(read_rs1(5), 20u);

        dut.rd_we_i = 0;
        dut.eval();
    }
};

// All registers initially zero
TEST_F(TestRegFile, ResetTest) {
    for (int i = 0; i < 32; i++) {
        EXPECT_EQ(read_rs1(i), 0u);
        EXPECT_EQ(read_rs2(i), 0u);
    }
}

// Basic register write
TEST_F(TestRegFile, WriteReadTest) {
    write(5, 42);

    EXPECT_EQ(read_rs1(5), 42u);
    EXPECT_EQ(read_rs2(5), 42u);
}

// Independent read ports
TEST_F(TestRegFile, DualReadTest) {
    write(1, 100);
    write(2, 200);

    EXPECT_EQ(read_rs1(1), 100u);
    EXPECT_EQ(read_rs2(2), 200u);
}

// Both ports can read the same register
TEST_F(TestRegFile, SameRegisterTest) {
    write(7, 123);

    EXPECT_EQ(read_rs1(7), 123u);
    EXPECT_EQ(read_rs2(7), 123u);
}

// Register zero cannot be modified
TEST_F(TestRegFile, ZeroRegisterTest) {
    write(0, 0xffffffffu);

    EXPECT_EQ(read_rs1(0), 0u);
    EXPECT_EQ(read_rs2(0), 0u);
}

// Disabled write
TEST_F(TestRegFile, WriteDisabledTest) {
    write(5, 10);
    write(5, 20, false);

    EXPECT_EQ(read_rs1(5), 10u);
}

// Overwrite existing register
TEST_F(TestRegFile, OverwriteTest) {
    write(5, 10);
    write(5, 20);

    EXPECT_EQ(read_rs1(5), 20u);
}

// Highest register address
TEST_F(TestRegFile, Register31Test) {
    write(31, 0x12345678u);

    EXPECT_EQ(read_rs1(31), 0x12345678u);
}

// Store full 32-bit value
TEST_F(TestRegFile, FullWidthTest) {
    write(10, 0xffffffffu);

    EXPECT_EQ(read_rs1(10), 0xffffffffu);
}

// Check every writable register
TEST_F(TestRegFile, AllRegistersTest) {
    for (uint32_t i = 1; i < 32; i++) {
        write(i, i * 100);
    }

    for (uint32_t i = 1; i < 32; i++) {
        EXPECT_EQ(read_rs1(i), i * 100);
        EXPECT_EQ(read_rs2(i), i * 100);
    }

    EXPECT_EQ(read_rs1(0), 0u);
}

// Reset clears previously written values
TEST_F(TestRegFile, ResetAfterWriteTest) {
    write(1, 100);
    write(2, 200);
    write(31, 300);

    reset();

    for (int i = 0; i < 32; i++) {
        EXPECT_EQ(read_rs1(i), 0u);
    }
}

// Check rising-edge write behaviour
TEST_F(TestRegFile, ClockedWriteTest) {
    check_clocked_write();
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}