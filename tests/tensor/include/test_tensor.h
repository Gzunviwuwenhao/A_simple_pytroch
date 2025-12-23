#ifndef TEST_TENSOR_H
#define TEST_TENSOR_H

#include <gtest/gtest.h>

namespace mytensor {
namespace mytest {
class test_tensor : public ::testing::Test {
  protected:
  void SetUp() override {
    // 在每个测试前执行的代码
  }

  void TearDown() override {
    // 在每个测试后执行的代码
  }

  public:
};
} // namespace mytest
} // namespace mytensor

#endif // TEST_TENSOR_H
