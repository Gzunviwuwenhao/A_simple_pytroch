#include "test_memory_pool.h"
#include "MemoryPool/concurrentAlloc.h"
#include <cstddef>
#include <gtest/gtest.h>
#include <thread>

namespace MemoryPool::mytest {

// 测试基本分配功能
TEST_F(test_memory_pool, ThreadTest) {
  std::thread t1(Alloc1);
  std::thread t2(Alloc2);
  t1.join();
  t2.join();
}

} // namespace MemoryPool::mytest
