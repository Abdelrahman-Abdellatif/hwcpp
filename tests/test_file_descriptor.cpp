#include <fcntl.h>
#include <gtest/gtest.h>

#include <type_traits>
#include <utility>

#include "hwcpp/file_descriptor.hpp"

namespace {

int openTestFd() {
  const int fd = ::open("/dev/null", O_RDONLY);
  return fd;
}

bool isOpen(int fd) { return fd >= 0 && ::fcntl(fd, F_GETFD) != -1; }

}  // namespace

TEST(FileDescriptor, DefaultIsInvalid) {
  hwcpp::FileDescriptor empty;
  EXPECT_FALSE(empty.valid());
  EXPECT_EQ(empty.get(), -1);
}

TEST(FileDescriptor, TakesOwnership) {
  const int raw_fd = openTestFd();
  ASSERT_GE(raw_fd, 0);

  hwcpp::FileDescriptor owner(raw_fd);
  EXPECT_TRUE(owner.valid());
  EXPECT_EQ(owner.get(), raw_fd);
}

TEST(FileDescriptor, DestructorCloses) {
  int raw_fd = -1;
  {
    hwcpp::FileDescriptor owner(openTestFd());
    raw_fd = owner.get();
    ASSERT_GE(raw_fd, 0);
  }
  EXPECT_FALSE(isOpen(raw_fd));
}

TEST(FileDescriptor, MoveConstructorTransfers) {
  hwcpp::FileDescriptor a(openTestFd());
  const int raw_fd = a.get();
  ASSERT_GE(raw_fd, 0);

  hwcpp::FileDescriptor b(std::move(a));
  EXPECT_FALSE(a.valid());
  EXPECT_EQ(b.get(), raw_fd);
  EXPECT_TRUE(isOpen(raw_fd));
}

TEST(FileDescriptor, MoveAssignmentClosesOld) {
  hwcpp::FileDescriptor a(openTestFd());
  hwcpp::FileDescriptor b(openTestFd());
  const int fd_a = a.get();
  const int fd_b = b.get();
  ASSERT_GE(fd_a, 0);
  ASSERT_GE(fd_b, 0);
  ASSERT_NE(fd_a, fd_b);

  b = std::move(a);
  EXPECT_FALSE(isOpen(fd_b));
  EXPECT_EQ(b.get(), fd_a);
  EXPECT_TRUE(isOpen(fd_a));
  EXPECT_FALSE(a.valid());
}

TEST(FileDescriptor, CopyIsDeleted) {
  static_assert(!std::is_copy_constructible_v<hwcpp::FileDescriptor>,
                "FileDescriptor must not be copy constructible");
  static_assert(!std::is_copy_assignable_v<hwcpp::FileDescriptor>,
                "FileDescriptor must not be copy assignable");
}