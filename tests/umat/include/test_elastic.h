#ifndef TEST_ELASTIC_H
#define TEST_ELASTIC_H
#include <gtest/gtest.h>

namespace myumat {
namespace mytest {
class test_elastic : public ::testing::Test {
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
} // namespace myumat

#endif // TEST_ELASTIC_H