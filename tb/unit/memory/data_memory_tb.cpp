

//does it store bytes in the right place and only change whe told 
//1. data.hex loads starting at x10000
//2. byte order little endian 
//3. write back reads the same 
//4. each byte enable writes only its byte and nothing else changes 

#include <cstdint> 
#include <cstdio> 

#include "gtest/gtest.h"
#include "Vdut.h"

using namespace std;

class DataMemTestbench : public ::testing:: Test
{
protected:
    Vdut dut;

    void SetUp() override
    {
        dut.clk_i = 0;
        dut.addr_i = 0;
        dut.byte_en_i = 0;
        dut.wdata_i = 0;
        dut.eval();
        // output: rdata_o 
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


    void write(uint32_t addr, uint32_t data, uint32_t byte_en){
        dut.addr_i = addr;
        dut.wdata_i = data;
        dut.byte_en_i = byte_en;
        tick();
        dut.byte_en_i = 0;
    }


    uint32_t read(uint32_t addr){
        dut.addr_i =addr;
        dut.eval();
        return dut.rdata_o;
    }
};


//data.hex loads starting at the starting addr 

TEST_F(DataMemTestbench, Starting){
    EXPECT_EQ(read(0x10000), 0xDDCCBBAAu);
}


//byte order is little endian 

TEST_F(DataMemTestbench, LittleEndian ){
    write(0x100, 0x11223344u, 0b1111);
    EXPECT_EQ(read(0x100) & 0xFFu, 0x44u);
    EXPECT_EQ(read(0x103) & 0xFFu, 0x11u);

}

//write back reads correctly 

TEST_F(DataMemTestbench, CorrectWrite){
    write(0x100, 0x11223344u, 0b1111);
    EXPECT_EQ(read(0x100), 0x11223344u);

}

//enable changes one byte but others stay the same 

TEST_F(DataMemTestbench, OneByte)
{
    write(0x200, 0xFFFFFFFFu, 0b1111);
    write(0x200, 0x000000ABu, 0b0001);

    EXPECT_EQ(read(0x200), 0xFFFFFFABu);
}

int main(int argc, char **argv)
{
    FILE *f = std::fopen("data.hex", "w");
    std::fputs("AA BB CC DD\n", f);
    std::fclose(f);

    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
