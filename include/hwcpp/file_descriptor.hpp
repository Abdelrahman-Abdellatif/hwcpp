/// @file file_descriptor.hpp
/// @brief
/// @owner Abdelrahman Abdellatif
/// Contact Abdelrahman0Abdellatif@gmail.com

#pragma once

#include <unistd.h>  // ::close

#include <utility>  // std::exchange

namespace hwcpp {

class FileDescriptor {
 public:
  // I Own nothing yet
  FileDescriptor() = default;

  // I own this fd now. explicit: no silent int -> object conversion.
  explicit FileDescriptor(int fd) noexcept : fd_(fd) {}

  // Destructor
  ~FileDescriptor() { reset(); }

  // Two owners would close twice, so forbid copying.
  /*we ban both to have the same fd, becosue if both share the same fd, and the
  first object destructor closed the fd, the other object destructor will give
  second one either fails or worse, closes a brand-new file that another thread
  just opened.
  */
  // Copy constructor
  FileDescriptor(const FileDescriptor&) = delete;
  // copy assignment operator overloading
  FileDescriptor& operator=(const FileDescriptor&) = delete;

  // New object takes the fd, the old one gets -1.
  FileDescriptor(FileDescriptor&& other) noexcept
      : fd_(std::exchange(other.fd_, -1)) {}

  // Same but checks if already an opened fd excited, then close it and open the
  // new one
  // move assginemnt
  FileDescriptor& operator=(FileDescriptor&& other) noexcept {
    if (this != &other) {
      reset();
      fd_ = std::exchange(other.fd_, -1);
    }
    return *this;
  }

  // Just looking: nothing changes.

  int get() const noexcept { return fd_; }

  bool valid() const noexcept { return fd_ >= 0; }

 private:
  void reset() noexcept {
    if (valid()) {
      ::close(fd_);
      fd_ = -1;
    }
  }
  int fd_{-1};
};

}  // namespace hwcpp
