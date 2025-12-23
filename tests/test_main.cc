#include <gtest/gtest.h>

auto main(int argc, char **argv) -> int {
  ::testing::GTEST_FLAG(color) = "yes";
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
