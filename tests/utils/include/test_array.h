#ifndef TEST_ARRAY_H
#define TEST_ARRAY_H
#include "allocator.h"
#include <gtest/gtest.h>
#include <iostream>

namespace mytensor::mytest
{
  class test_array : public ::testing::Test
  {
  protected:
    void SetUp() override
    {
      // 在每个测试前执行的代码
      myutils::CacheAlloc::print_info();
      std::cout << "===============================" << std::endl;
    }

    void TearDown() override
    {
      // 在每个测试后执行的代码
    }

  public:
  };
} // namespace mytensor::mytest

#endif // TEST_ARRAY_H
