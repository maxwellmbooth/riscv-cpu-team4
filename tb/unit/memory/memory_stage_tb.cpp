//does each load/store read and write exactly the bytes it should
//1. stores write the right number of bytes (sb 1, sh 2, sw 4) and nothing else changes
//2. unsigned loads fill the top bits with 0s
//3. signed loads copy the sign bit (checked with a negative and a positive byte)
//4. data comes back the same as it went in
//5. nothing is written when mem_we_i is off
//6. replay of the brief's test 3 (sb 100, sb 200, lbu both)

#include <cstdint>
#include <cstdio>

#include "gtest/gtest.h"
#include "Vdut.h"

using namespace std;

//enum values from the package, must match riscv_pkg if it changes
const uint8_t STORE_BYTE = 1;
const uint8_t STORE_HALF = 2;
const uint8_t STORE_WORD = 3;

const uint8_t LOAD_BYTE  = 1;
const uint8_t LOAD_BYTEU = 2;
const uint8_t LOAD_HALF  = 3;
const uint8_t LOAD_HALFU = 4;
const uint8_t LOAD_WORD  = 5;

class MemStageTestbench : public ::testing:: Test
{
protected:
    Vdut dut;

    void SetUp() override
    {
        dut.clk_i = 0;
        dut.addr_i = 0;
        dut.store_data_i = 0;
        dut.mem_we_i = 0;
        dut.store_op_i = 0;
        dut.load_op_i = 0;
        dut.eval();
        // output: load_data_o
    }

    void TearDown() override
    {
        dut.final();
    }

    // one rising clock edge
    void tick()
    {
        dut.clk_i = 0;
        dut.eval();
        dut.clk_i = 1;
        dut.eval();
    }


    //store: turn mem_we_i on, tick, turn it off again
    void store(uint32_t addr, uint32_t data, uint32_t op){
        dut.addr_i = addr;
        dut.store_data_i = data;
        dut.store_op_i = op;
        dut.mem_we_i = 1;
        tick();
        dut.mem_we_i = 0;
    }


    //load: reads are instant so no tick
    uint32_t load(uint32_t addr, uint32_t op){
        dut.addr_i =addr;
        dut.load_op_i = op;
        dut.eval();
        return dut.load_data_o;
    }
};


//lbu fills the top 24 bits with 0s

TEST_F(MemStageTestbench, SbLbu){
    store(0x100, 0x123456C8u, STORE_BYTE);
    EXPECT_EQ(load(0x100, LOAD_BYTEU), 0x000000C8u);
}


//lb copies the sign bit (0xC8 has its top bit set so it's negative)

TEST_F(MemStageTestbench, LbNegative ){
    store(0x100, 0x123456C8u, STORE_BYTE);
    EXPECT_EQ(load(0x100, LOAD_BYTE), 0xFFFFFFC8u);

}

//lb with top bit 0 doesn't sign fill

TEST_F(MemStageTestbench, LbPositive){
    store(0x100, 0x0000007Fu, STORE_BYTE);
    EXPECT_EQ(load(0x100, LOAD_BYTE), 0x0000007Fu);

}

//sh stores 2 bytes, lhu fills with 0s, lh copies the sign bit

TEST_F(MemStageTestbench, ShLhLhu)
{
    store(0x110, 0x00008001u, STORE_HALF);

    EXPECT_EQ(load(0x110, LOAD_HALFU), 0x00008001u);
    EXPECT_EQ(load(0x110, LOAD_HALF), 0xFFFF8001u);
}

//sw then lw gives the same word back

TEST_F(MemStageTestbench, SwLw)
{
    store(0x120, 0xDEADBEEFu, STORE_WORD);

    EXPECT_EQ(load(0x120, LOAD_WORD), 0xDEADBEEFu);
}

//sb only changes 1 byte, the other 3 stay the same

TEST_F(MemStageTestbench, SbOneByte)
{
    store(0x130, 0xFFFFFFFFu, STORE_WORD);
    store(0x130, 0x00000000u, STORE_BYTE);

    EXPECT_EQ(load(0x130, LOAD_WORD), 0xFFFFFF00u);
}

//mem_we_i off means nothing gets written even with a store op set

TEST_F(MemStageTestbench, NoWriteWhenWeLow)
{
    store(0x140, 0xDEADBEEFu, STORE_WORD);

    dut.addr_i = 0x140;
    dut.store_data_i = 0x11111111u;
    dut.store_op_i = STORE_WORD;
    dut.mem_we_i = 0;
    tick();

    EXPECT_EQ(load(0x140, LOAD_WORD), 0xDEADBEEFu);
}

//same as the brief's test 3 (3_lbu_sb.s)

TEST_F(MemStageTestbench, Test3Replay)
{
    store(0x10000, 100, STORE_BYTE);
    store(0x10001, 200, STORE_BYTE);

    EXPECT_EQ(load(0x10000, LOAD_BYTEU), 100u);
    EXPECT_EQ(load(0x10001, LOAD_BYTEU), 200u);
}

int main(int argc, char **argv)
{
    //memory loads data.hex at startup so it has to exist (empty is fine)
    FILE *f = std::fopen("data.hex", "w");
    std::fclose(f);

    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}