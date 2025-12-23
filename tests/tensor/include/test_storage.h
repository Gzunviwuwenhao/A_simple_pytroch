#ifndef TEST_STORAGE_H
#define TEST_STORAGE_H
#include <gtest/gtest.h>

namespace mytensor::mytest {
class test_storage : public ::testing::Test {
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

#endif // TEST_STORAGE_H
