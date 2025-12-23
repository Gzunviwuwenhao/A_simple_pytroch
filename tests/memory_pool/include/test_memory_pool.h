#ifndef TESTS_UTILS_INCLUDE_TEST_MEMORY_POOL_H
#define TESTS_UTILS_INCLUDE_TEST_MEMORY_POOL_H
#include "concurrentAlloc.h"
#include <cstddef>
#include <gtest/gtest.h>

namespace MemoryPool::mytest {
struct TreeNode // 一个树结构的节点，等会申请空间的时候就用这个树节点来申请
{
  int val_{0};
  TreeNode *left_{nullptr};
  TreeNode *right_{nullptr};
};
void Alloc1() {
  for (size_t i = 0; i < 5; ++i) {
    ConcurrentAlloc(6);
  }
}
void Alloc2() {
  for (size_t i = 0; i < 5; ++i) {
    ConcurrentAlloc(7);
  }
}

class test_memory_pool : public ::testing::Test {
protected:
  void SetUp() override {
    // 在每个测试前执行的代码
  }

  void TearDown() override {
    // 在每个测试后执行的代码
  }

public:
};
} // namespace MemoryPool::mytest
#endif // TESTS_UTILS_INCLUDE_TEST_MEMORY_POOL_H
