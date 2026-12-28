#include <fcntl.h>

#include <iostream>
#include <utility>

#include "hwcpp/file_descriptor.hpp"

int main() {
  hwcpp::FileDescriptor first(::open("/etc/hostname", O_RDONLY));
  if (!first.valid()) {
    std::cerr << "open failed\n";
    return 1;
  }
  std::cout << "fd = " << first.get() << '\n';

  hwcpp::FileDescriptor second(std::move(first));
  std::cout << "first valid: " << first.valid() << '\n';    // 0
  std::cout << "second valid: " << second.valid() << '\n';  // 1
}  // second closes the fd here