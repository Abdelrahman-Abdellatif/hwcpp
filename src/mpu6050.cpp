#include "hwcpp/mpu6050.hpp"

namespace {

constexpr std::uint8_t kPowerMgmt1 = 0x6B;
constexpr std::uint8_t kWhoAmI = 0x75;
constexpr std::uint8_t kExpectedId = 0x68;
constexpr std::uint8_t kWakeValue = 0x00;

}  // namespace

namespace hwcpp {

Mpu6050::Mpu6050(II2cBus& bus, std::uint8_t address)
    : bus_(bus), address_(address) {}

bool Mpu6050::isPresent() {
  return bus_.readRegister(address_, kWhoAmI) == kExpectedId;
}

void Mpu6050::wakeUp() {
  bus_.writeRegister(address_, kPowerMgmt1, kWakeValue);
}

}  // namespace hwcpp