#ifndef TEST_TENSOR_IMPL_H
#define TEST_TENSOR_IMPL_H
#include <gtest/gtest.h>

namespace mytensor::mytest {
class test_tensor_impl : public ::testing::Test {
protected:
  void SetUp() override {
    // 在每个测试前执行的代码
  }

  void TearDown() override {
    // 在每个测试后执行的代码
  }

public:
};
} // namespace mytensor::mytest

#endif // TEST_TENSOR_IMPL_H
