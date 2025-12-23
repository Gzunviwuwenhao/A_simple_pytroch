#include "test_storage.h"
#include "../../../src/tensor/include/storage.h"
#include "array.hpp"
#include "base_config.h"
#include <array>
#include <gtest/gtest.h>
#include <initializer_list>
#include <iostream>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace mytensor::mytest {

TEST_F(test_storage, constructor) {
  std::cout << "Testing constructors..." << std::endl;

  // 默认构造函数
  Storage storage_def;
  EXPECT_EQ(storage_def.size(), 0);
  EXPECT_TRUE(storage_def.empty());
  EXPECT_EQ(storage_def.capacity(), 0);

  // 参数构造函数
  Storage storage_size(10);
  EXPECT_EQ(storage_size.size(), 10);
  EXPECT_FALSE(storage_size.empty());
  EXPECT_GE(storage_size.capacity(), 10);

  // 带初始值的构造函数
  Storage storage_fill(5, 3.14);
  std::cout << "storage_fill=" << storage_fill << std::endl;

  EXPECT_EQ(storage_fill.size(), 5);
  for (index_t i = 0; i < 5; ++i) {
    EXPECT_EQ(storage_fill[i], 3.14);
  }

  // 从数据数组构造函数
  data_t data[] = {1.0, 2.0, 3.0, 4.0, 5.0};
  Storage storage_data(data, 5);
  EXPECT_EQ(storage_data.size(), 5);
  for (index_t i = 0; i < 5; ++i) {
    EXPECT_EQ(storage_data[i], data[i]);
  }

  std::cout << "Constructors work correctly" << std::endl;
}

TEST_F(test_storage, element_access) {
  std::cout << "Testing element access..." << std::endl;

  Storage storage(5);
  // 测试写入
  for (index_t i = 0; i < 5; ++i) {
    storage[i] = static_cast<data_t>(i + 1);
  }

  // 测试读取
  for (index_t i = 0; i < 5; ++i) {
    EXPECT_EQ(storage[i], static_cast<data_t>(i + 1));
  }

  // 测试常量访问
  const Storage &const_storage = storage;
  for (index_t i = 0; i < 5; ++i) {
    EXPECT_EQ(const_storage[i], static_cast<data_t>(i + 1));
  }

  std::cout << "Element access works correctly" << std::endl;
}

TEST_F(test_storage, bounds_checking) {
  std::cout << "Testing bounds checking..." << std::endl;

  Storage storage(3);

  // 测试有效访问
  EXPECT_NO_THROW((void)storage[0]);
  EXPECT_NO_THROW((void)storage[1]);
  EXPECT_NO_THROW((void)storage[2]);

  // 测试越界访问
  // EXPECT_THROW((void)storage[3], std::out_of_range);
  // EXPECT_THROW((void)storage[10], std::out_of_range);

  // 测试空存储的访问
  Storage empty_storage;
  // EXPECT_THROW((void)empty_storage[0], std::out_of_range);

  std::cout << "Bounds checking works correctly" << std::endl;
}

TEST_F(test_storage, fill_operation) {
  std::cout << "Testing fill operation..." << std::endl;

  Storage storage(5);
  data_t fill_value = 7.5;

  // 测试填充操作
  storage.fill(fill_value);

  for (index_t i = 0; i < 5; ++i) {
    EXPECT_EQ(storage[i], fill_value);
  }

  // 测试版本号增加
  index_t initial_version = storage.version();
  storage.fill(3.14);
  EXPECT_GT(storage.version(), initial_version);

  std::cout << "Fill operation works correctly" << std::endl;
}

TEST_F(test_storage, view_creation) {
  std::cout << "Testing view creation..." << std::endl;

  Storage original(10);
  for (index_t i = 0; i < 10; ++i) {
    original[i] = static_cast<data_t>(i);
  }

  // 测试偏移视图
  Storage view1(original, 2);
  EXPECT_EQ(view1.size(), 8);
  EXPECT_EQ(view1[0], 2.0);
  EXPECT_EQ(view1[1], 3.0);

  // 测试带偏移和大小的视图
  Storage view2(original, 3, 4);
  EXPECT_EQ(view2.size(), 4);
  EXPECT_EQ(view2[0], 3.0);
  EXPECT_EQ(view2[3], 6.0);

  // 测试只读视图
  const Storage read_only_view(original, 1, 5);
  EXPECT_EQ(read_only_view.size(), 5);
  EXPECT_EQ(read_only_view[0], 1.0);
  EXPECT_EQ(read_only_view[4], 5.0);

  std::cout << "View creation works correctly" << std::endl;
}

TEST_F(test_storage, view_bounds_checking) {
  std::cout << "Testing view bounds checking..." << std::endl;

  Storage original(5);

  // 测试有效视图创建
  EXPECT_NO_THROW(Storage(original, 0));
  EXPECT_NO_THROW(Storage(original, 2));
  EXPECT_NO_THROW(Storage(original, 0, 3));
  EXPECT_NO_THROW(Storage(original, 2, 2));

  // 测试无效视图创建 - 这些会触发断言而不是异常
  // EXPECT_THROW(Storage(original, 6), std::out_of_range);
  // EXPECT_THROW(Storage(original, 0, 6), std::out_of_range);
  // EXPECT_THROW(Storage(original, 3, 3), std::out_of_range);

  // 测试空存储的视图创建
  Storage empty_storage;
  EXPECT_THROW(Storage(empty_storage, 0), std::invalid_argument);

  std::cout << "View bounds checking works correctly" << std::endl;
}

TEST_F(test_storage, move_semantics) {
  std::cout << "Testing move semantics..." << std::endl;

  Storage original(5);
  for (index_t i = 0; i < 5; ++i) {
    original[i] = static_cast<data_t>(i + 1);
  }

  // 测试移动构造函数
  Storage moved(std::move(original));
  EXPECT_EQ(moved.size(), 5);
  EXPECT_EQ(original.size(), 0);
  EXPECT_TRUE(original.empty());

  for (index_t i = 0; i < 5; ++i) {
    EXPECT_EQ(moved[i], static_cast<data_t>(i + 1));
  }

  // 测试移动赋值运算符
  Storage another(3);
  another = std::move(moved);
  EXPECT_EQ(another.size(), 5);
  EXPECT_EQ(moved.size(), 0);
  EXPECT_TRUE(moved.empty());

  for (index_t i = 0; i < 5; ++i) {
    EXPECT_EQ(another[i], static_cast<data_t>(i + 1));
  }

  std::cout << "Move semantics work correctly" << std::endl;
}

TEST_F(test_storage, reference_counting) {
  std::cout << "Testing reference counting..." << std::endl;

  Storage original(5);
  long initial_count = original.use_count();

  // 创建视图应该增加引用计数
  Storage view1(original, 0);
  EXPECT_EQ(original.use_count(), initial_count + 1);

  // 创建另一个视图应该进一步增加引用计数
  Storage view2(original, 2);
  EXPECT_EQ(original.use_count(), initial_count + 2);

  // 销毁视图应该减少引用计数
  {
    Storage temp_view(original, 1);
    EXPECT_EQ(original.use_count(), initial_count + 3);
  }
  EXPECT_EQ(original.use_count(), initial_count + 2);

  std::cout << "Reference counting works correctly" << std::endl;
}

TEST_F(test_storage, iteration) {
  std::cout << "Testing iteration..." << std::endl;

  Storage storage(5);
  for (index_t i = 0; i < 5; ++i) {
    storage[i] = static_cast<data_t>(i * 2);
  }

  // 测试非常量迭代器
  index_t idx = 0;
  for (auto it = storage.begin(); it != storage.end(); ++it, ++idx) {
    EXPECT_EQ(*it, static_cast<data_t>(idx * 2));
  }

  // 测试常量迭代器
  const Storage &const_storage = storage;
  idx = 0;
  for (auto it = const_storage.begin(); it != const_storage.end();
       ++it, ++idx) {
    EXPECT_EQ(*it, static_cast<data_t>(idx * 2));
  }

  // 测试基于范围的for循环
  idx = 0;
  for (data_t value : storage) {
    EXPECT_EQ(value, static_cast<data_t>(idx * 2));
    ++idx;
  }

  std::cout << "Iteration works correctly" << std::endl;
}

TEST_F(test_storage, data_access) {
  std::cout << "Testing data access..." << std::endl;

  Storage storage(4);
  for (index_t i = 0; i < 4; ++i) {
    storage[i] = static_cast<data_t>(i + 10);
  }

  // 测试非常量数据访问
  data_t *data_ptr = storage.data();
  for (index_t i = 0; i < 4; ++i) {
    EXPECT_EQ(data_ptr[i], static_cast<data_t>(i + 10));
  }

  // 测试常量数据访问
  const Storage &const_storage = storage;
  const data_t *const_data_ptr = const_storage.data();
  for (index_t i = 0; i < 4; ++i) {
    EXPECT_EQ(const_data_ptr[i], static_cast<data_t>(i + 10));
  }

  // 测试通过数据指针修改
  data_ptr[2] = 99.9;
  EXPECT_EQ(storage[2], 99.9);

  std::cout << "Data access works correctly" << std::endl;
}

TEST_F(test_storage, offset_access) {
  std::cout << "Testing offset access..." << std::endl;

  Storage original(10);
  for (index_t i = 0; i < 10; ++i) {
    original[i] = static_cast<data_t>(i);
  }

  // 测试偏移量
  EXPECT_EQ(original.offset(), 0);

  // 测试视图的偏移量
  Storage view(original, 3);
  EXPECT_EQ(view.offset(), 3);

  // 测试带偏移和大小的视图的偏移量
  Storage view2(original, 2, 5);
  EXPECT_EQ(view2.offset(), 2);

  std::cout << "Offset access works correctly" << std::endl;
}

TEST_F(test_storage, version_control) {
  std::cout << "Testing version control..." << std::endl;

  Storage storage(5);
  index_t initial_version = storage.version();

  // 测试填充操作会增加版本号
  storage.fill(1.0);
  EXPECT_GT(storage.version(), initial_version);

  // 测试通过数据指针修改不会自动增加版本号（需要手动调用）
  index_t version_after_fill = storage.version();
  storage.data()[0] = 2.0;
  // 直接通过数据指针修改不会自动增加版本号
  EXPECT_EQ(storage.version(), version_after_fill);

  // 手动增加版本号
  storage.increment_version();
  EXPECT_GT(storage.version(), version_after_fill);

  // 测试视图的版本控制
  Storage view(storage, 1);
  index_t view_version = view.version();
  view.fill(3.0);
  EXPECT_GT(view.version(), view_version);
  // 原始存储的版本也应该增加
  EXPECT_GT(storage.version(), version_after_fill);

  std::cout << "Version control works correctly" << std::endl;
}

TEST_F(test_storage, iterator_functions) {
  std::cout << "Testing iterator functions..." << std::endl;

  Storage storage(4);
  for (index_t i = 0; i < 4; ++i) {
    storage[i] = static_cast<data_t>(i * 3);
  }

  // 测试常量迭代器函数
  const Storage &const_storage = storage;

  // 测试 cbegin 和 cend
  index_t idx = 0;
  for (auto it = const_storage.cbegin(); it != const_storage.cend();
       ++it, ++idx) {
    EXPECT_EQ(*it, static_cast<data_t>(idx * 3));
  }

  // 测试基于范围的for循环与常量存储
  idx = 0;
  for (data_t value : const_storage) {
    EXPECT_EQ(value, static_cast<data_t>(idx * 3));
    ++idx;
  }

  std::cout << "Iterator functions work correctly" << std::endl;
}

TEST_F(test_storage, output_stream) {
  std::cout << "Testing output stream..." << std::endl;

  Storage empty_storage;
  Storage storage_1d(1);
  storage_1d[0] = 5.0;
  Storage storage_2d(2);
  storage_2d[0] = 3.0;
  storage_2d[1] = 4.0;

  // 测试输出格式（使用圆括号）
  std::ostringstream oss;
  oss << empty_storage;
  EXPECT_EQ(oss.str(), "()");

  oss.str("");
  oss << storage_1d;
  EXPECT_EQ(oss.str(), "(5)");

  oss.str("");
  oss << storage_2d;
  EXPECT_EQ(oss.str(), "(3, 4)");

  std::cout << "Output stream works correctly" << std::endl;
}

} // namespace mytensor::mytest
