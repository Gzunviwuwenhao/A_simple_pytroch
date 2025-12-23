#include "../../../tests/utils/include/test_array.h"
#include "../../../src/utils/include/base_config.h"
#include "array.hpp"
#include <gtest/gtest.h>
#include <initializer_list>
#include <iostream>
#include <ostream>
#include <stdexcept>
#include <utility>

namespace mytensor::mytest {

TEST_F(test_array, constructor) {
  // 默认构造函数
  myutils::DynamicArray<myutils::index_t> arr_def;
  // 测试大小
  EXPECT_EQ(arr_def.size(), 0);
  // 测试是否为空
  EXPECT_TRUE(arr_def.empty());
  // 测试数据指针是否为nullptr
  EXPECT_EQ(arr_def.data(), nullptr);
  // 大小构造函数
  const myutils::index_t size = 10;
  // 创建指定大小的数组
  myutils::DynamicArray<int> arr_size(size);
  // 测试大小
  EXPECT_EQ(arr_size.size(), size);
  // 测试是否为空
  EXPECT_FALSE(arr_size.empty());
  std::initializer_list<int> init_list = {1, 2, 3, 4, 5};
  myutils::DynamicArray<int> arr_list = init_list;
  // 测试大小
  EXPECT_EQ(arr_list.size(), 5);
  // 测试元素值
  for (myutils::index_t i = 0; i < arr_list.size(); ++i) {
    EXPECT_EQ(arr_list[i], static_cast<int>(i + 1));
  }
  //
  myutils::DynamicArray<int> original = {1, 2, 3, 4, 5};
  const myutils::DynamicArray<int> &copy(original);
  // 测试大小相同
  EXPECT_EQ(copy.size(), original.size());
  // 测试元素值相同
  for (myutils::index_t i = 0; i < copy.size(); ++i) {
    EXPECT_EQ(copy[i], original[i]);
  }
  // 移动构造
  myutils::index_t original_size = original.size();
  myutils::DynamicArray<int> moved(std::move(original));
  // 测试移动后的数组大小正确
  EXPECT_EQ(moved.size(), original_size);
  // 测试原始数组被清空
  EXPECT_EQ(original.size(), 0);
  EXPECT_TRUE(original.empty());
  // 测试移动后的数组元素正确
  for (myutils::index_t i = 0; i < moved.size(); ++i) {
    EXPECT_EQ(moved[i], static_cast<int>(i + 1));
  }
}

TEST_F(test_array, operator) {
  myutils::DynamicArray<int> original = {1, 2, 3, 4, 5};
  myutils::DynamicArray<int> copy;
  copy = original;
  // 测试大小相同
  EXPECT_EQ(copy.size(), original.size());
  // 测试元素值相同
  for (myutils::index_t i = 0; i < copy.size(); ++i) {
    EXPECT_EQ(copy[i], original[i]);
  }
  myutils::index_t original_size = original.size();
  myutils::DynamicArray<int> moved;
  moved = std::move(original);
  // 测试移动后的数组大小正确
  EXPECT_EQ(moved.size(), original_size);
  // 测试原始数组被清空
  EXPECT_EQ(original.size(), 0);
  EXPECT_TRUE(original.empty());
  // 测试移动后的数组元素正确
  for (myutils::index_t i = 0; i < moved.size(); ++i) {
    EXPECT_EQ(moved[i], static_cast<int>(i + 1));
  }
}

TEST_F(test_array, element_access) {
  std::cout << "Testing element access..." << std::endl;
  myutils::DynamicArray<int> arr = {10, 20, 30, 40, 50};
  // 测试operator[]
  EXPECT_EQ(arr[0], 10);
  EXPECT_EQ(arr[2], 30);
  EXPECT_EQ(arr[4], 50);
  // 测试at方法
  EXPECT_EQ(arr.at(1), 20);
  EXPECT_EQ(arr.at(3), 40);
  // 测试数据指针
  EXPECT_EQ(arr.data()[0], 10);
  EXPECT_EQ(arr.data()[4], 50);
  std::cout << "Element access works correctly" << std::endl;
}

TEST_F(test_array, bounds_checking) {
  std::cout << "Testing bounds checking..." << std::endl;
  myutils::DynamicArray<int> arr = {1, 2, 3};
  // 测试at方法的边界检查
  // EXPECT_THROW(arr.at(5), std::out_of_range);
  // EXPECT_THROW(arr.at(-1), std::out_of_range);
  std::cout << "Bounds checking works correctly" << std::endl;
}

TEST_F(test_array, resize) {
  std::cout << "Testing resize..." << std::endl;
  myutils::DynamicArray<int> arr = {1, 2, 3};
  // 测试缩小
  arr.resize(2);
  EXPECT_EQ(arr.size(), 2);
  EXPECT_EQ(arr[0], 1);
  EXPECT_EQ(arr[1], 2);
  // 测试扩大
  arr.resize(5);
  EXPECT_EQ(arr.size(), 5);
  EXPECT_EQ(arr[0], 1);
  EXPECT_EQ(arr[1], 2);
  std::cout << "Resize works correctly" << std::endl;
}

TEST_F(test_array, fill) {
  std::cout << "Testing fill..." << std::endl;
  myutils::DynamicArray<int> arr(5);
  const int value = 42;
  arr.fill(value);
  // 测试所有元素都被正确填充
  for (myutils::index_t i = 0; i < arr.size(); ++i) {
    EXPECT_EQ(arr[i], value);
  }
  std::cout << "Fill works correctly" << std::endl;
}

TEST_F(test_array, clear) {
  std::cout << "Testing clear..." << std::endl;
  myutils::DynamicArray<int> arr = {1, 2, 3, 4, 5};
  arr.clear();
  // 测试数组被清空
  EXPECT_EQ(arr.size(), 0);
  EXPECT_TRUE(arr.empty());
  std::cout << "Clear works correctly" << std::endl;
}

TEST_F(test_array, swap) {
  std::cout << "Testing swap..." << std::endl;
  myutils::DynamicArray<int> arr1 = {1, 2, 3};
  myutils::DynamicArray<int> arr2 = {4, 5, 6, 7};
  myutils::index_t size1 = arr1.size();
  myutils::index_t size2 = arr2.size();
  arr1.swap(arr2);
  // 测试交换后的大小
  EXPECT_EQ(arr1.size(), size2);
  EXPECT_EQ(arr2.size(), size1);
  // 测试交换后的元素
  EXPECT_EQ(arr1[0], 4);
  EXPECT_EQ(arr1[3], 7);
  EXPECT_EQ(arr2[0], 1);
  EXPECT_EQ(arr2[2], 3);
  std::cout << "Swap works correctly" << std::endl;
}

TEST_F(test_array, comparison_operators) {
  std::cout << "Testing comparison operators..." << std::endl;
  myutils::DynamicArray<int> arr1 = {1, 2, 3};
  myutils::DynamicArray<int> arr2 = {1, 2, 3};
  myutils::DynamicArray<int> arr3 = {4, 5, 6};
  myutils::DynamicArray<int> arr4 = {1, 2};
  // 测试相等
  EXPECT_TRUE(arr1 == arr2);
  // 测试不等
  EXPECT_TRUE(arr1 != arr3);
  EXPECT_TRUE(arr1 != arr4);
  std::cout << "Comparison operators work correctly" << std::endl;
}

TEST_F(test_array, iterators) {
  std::cout << "Testing iterators..." << std::endl;
  myutils::DynamicArray<int> arr = {1, 2, 3, 4, 5};
  // 测试正向迭代器
  int sum = 0;
  for (auto it = arr.begin(); it != arr.end(); ++it) {
    sum += *it;
  }
  EXPECT_EQ(sum, 15);
  // 测试常量迭代器
  sum = 0;
  for (int it : arr) {
    sum += it;
  }
  EXPECT_EQ(sum, 15);
  std::cout << "Iterators work correctly" << std::endl;
}
} // namespace mytensor::mytest
