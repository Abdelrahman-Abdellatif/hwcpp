#pragma once
#include <cstdint>

namespace hwcpp {

class II2cBus {
 public:
  virtual ~II2cBus() = default;

  // "= 0" means pure virtual: child classes must implement it
  virtual std::uint8_t readRegister(std::uint8_t addr, std::uint8_t reg) = 0;
  virtual void writeRegister(std::uint8_t addr, std::uint8_t reg,
                             std::uint8_t value) = 0;

};  // class II2cBus

}  // namespace hwcpp