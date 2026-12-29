#include <gtest/gtest.h>

#include <cstdint>

#include "fake_i2c_bus.hpp"
#include "hwcpp/mpu6050.hpp"

namespace {

constexpr std::uint8_t kRegPowerMgmt1 = 0x6B;
constexpr std::uint8_t kRegWhoAmI = 0x75;
constexpr std::uint8_t kExpectedId = 0x68;
constexpr std::uint8_t kSleepValue = 0x40;
constexpr std::uint8_t kAltAddress = 0x69;

}  // namespace

TEST(Mpu6050, DetectsSensorById) {
  FakeI2cBus bus;
  bus.regs[kRegWhoAmI] = kExpectedId;
  hwcpp::Mpu6050 sensor(bus);

  EXPECT_TRUE(sensor.isPresent());
}

TEST(Mpu6050, RejectsWrongId) {
  FakeI2cBus bus;
  bus.regs[kRegWhoAmI] = 0x00;
  hwcpp::Mpu6050 sensor(bus);

  EXPECT_FALSE(sensor.isPresent());
}

TEST(Mpu6050, WakeUpClearsSleepRegister) {
  FakeI2cBus bus;
  bus.regs[kRegPowerMgmt1] = kSleepValue;
  hwcpp::Mpu6050 sensor(bus);

  sensor.wakeUp();

  EXPECT_EQ(bus.regs[kRegPowerMgmt1], 0x00);
}

TEST(Mpu6050, UsesGivenAddress) {
  FakeI2cBus bus;
  bus.regs[kRegWhoAmI] = kExpectedId;
  hwcpp::Mpu6050 sensor(bus, kAltAddress);

  EXPECT_TRUE(sensor.isPresent());
  EXPECT_EQ(bus.lastAddr, kAltAddress);
}