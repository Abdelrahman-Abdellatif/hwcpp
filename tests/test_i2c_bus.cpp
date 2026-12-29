#include <gtest/gtest.h>

#include "fake_i2c_bus.hpp"

TEST(FakeI2cBus, ReadsBackWrittenValue) {
  FakeI2cBus fake;
  hwcpp::II2cBus& bus = fake;  // use it through the interface

  bus.writeRegister(0x68, 0x6B, 0x42);

  EXPECT_EQ(bus.readRegister(0x68, 0x6B), 0x42);
}