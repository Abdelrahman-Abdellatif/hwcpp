#pragma once

#include <cstdint>

#include "hwcpp/i2c_bus.hpp"

namespace hwcpp {

class Mpu6050 {
 public:
  static constexpr std::uint8_t kDefaultAddress = 0x68;

  explicit Mpu6050(II2cBus& bus, std::uint8_t address = kDefaultAddress);

  bool isPresent();
  void wakeUp();

 private:
  II2cBus& bus_;
  std::uint8_t address_;

};  // calss Mpu6050

}  // namespace hwcpp