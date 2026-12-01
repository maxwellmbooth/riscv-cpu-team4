#include <cstdint>

#include "gtest/gtest.h"
#include "Vdut.h"

class TestLoadExtend : public ::testing::Test
{
    Vdut dut;

    void SetUp() override
    {
        dut.load_ext = 0;
        dut.read_data = 0;
        dut.addr_offset = 0;
    }

    void TearDown() override
    {
        dut.final();
    }

protected:
    std::uint32_t extend(std::uint8_t format,
                         std::uint32_t data,
                         std::uint8_t offset)
    {
        dut.load_ext = format;
        dut.read_data = data;
        dut.addr_offset = offset;
        dut.eval();
        return dut.load_data;
    }
};

TEST_F(TestLoadExtend, LBTest)
{
    EXPECT_EQ(extend(0, 0xAABBCCDDu, 0), 0xFFFFFFDDu);
    EXPECT_EQ(extend(0, 0xAABBCCDDu, 1), 0xFFFFFFCCu);
    EXPECT_EQ(extend(0, 0xAABBCCDDu, 2), 0xFFFFFFBBu);
    EXPECT_EQ(extend(0, 0xAABBCCDDu, 3), 0xFFFFFFAAu);
    EXPECT_EQ(extend(0, 0x11223344u, 0), 0x00000044u);
}

TEST_F(TestLoadExtend, LHTest)
{
    EXPECT_EQ(extend(1, 0xAABBCCDDu, 0), 0xFFFFCCDDu);
    EXPECT_EQ(extend(1, 0xAABBCCDDu, 2), 0xFFFFAABBu);
    EXPECT_EQ(extend(1, 0x11223344u, 0), 0x00003344u);
}

TEST_F(TestLoadExtend, LWTest)
{
    EXPECT_EQ(extend(2, 0xAABBCCDDu, 0), 0xAABBCCDDu);
}

TEST_F(TestLoadExtend, LBUTest)
{
    EXPECT_EQ(extend(4, 0xAABBCCDDu, 0), 0x000000DDu);
    EXPECT_EQ(extend(4, 0xAABBCCDDu, 1), 0x000000CCu);
    EXPECT_EQ(extend(4, 0xAABBCCDDu, 2), 0x000000BBu);
    EXPECT_EQ(extend(4, 0xAABBCCDDu, 3), 0x000000AAu);
}

TEST_F(TestLoadExtend, LHUTest)
{
    EXPECT_EQ(extend(5, 0xAABBCCDDu, 0), 0x0000CCDDu);
    EXPECT_EQ(extend(5, 0xAABBCCDDu, 2), 0x0000AABBu);
}

TEST_F(TestLoadExtend, DefaultTest)
{
    EXPECT_EQ(extend(7, 0xAABBCCDDu, 0), 0x00000000u);
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}