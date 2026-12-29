#pragma once

#include <cstdint>
#include <map>

#include "hwcpp/i2c_bus.hpp"

// Pretends to be the I2C hardware. A map plays the role of the registers.
class FakeI2cBus : public hwcpp::II2cBus {
 public:
  // map tkaes key and value
  // Key = register address
  // Value = byte stored in that register
  std::map<std::uint8_t, std::uint8_t> regs;

  std::uint8_t lastAddr = 0;

  std::uint8_t readRegister(std::uint8_t addr, std::uint8_t reg) override {
    lastAddr = addr;
    return regs[reg];
  }
  void writeRegister(std::uint8_t addr, std::uint8_t reg,
                     std::uint8_t value) override {
    lastAddr = addr;
    regs[reg] = value;
  }
};