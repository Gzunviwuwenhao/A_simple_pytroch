#include "test_shape.h"
#include "../../../src/tensor/include/shape.h"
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

TEST_F(test_shape, constructor) {
  // 默认构造函数
  Shape shape_def;
  // 测试维度数量
  EXPECT_EQ(shape_def.ndim(), 0);
  // 测试总元素数量
  EXPECT_EQ(shape_def.dsize(), 0);
  // 初始化列表构造函数
  std::initializer_list<myutils::index_t> init_list = {2, 3, 4};
  Shape shape_list = init_list;
  // 测试维度数量
  EXPECT_EQ(shape_list.ndim(), 3);
  // 测试总元素数量
  EXPECT_EQ(shape_list.dsize(), 24);
  // 测试各个维度大小
  EXPECT_EQ(shape_list[0], 2);
  EXPECT_EQ(shape_list[1], 3);
  EXPECT_EQ(shape_list[2], 4);
  // print shape_
  std::cout << "shape=" << shape_list << std::endl;
  // 数组构造函数
  std::array<myutils::index_t, 4> dims = {5, 6, 7, 8};
  index_t ndim = 4;
  Shape shape_array(dims.data(), ndim);
  // 测试维度数量
  EXPECT_EQ(shape_array.ndim(), 4);
  // 测试总元素数量
  EXPECT_EQ(shape_array.dsize(), 1680);
  // 测试各个维度大小
  EXPECT_EQ(shape_array[0], 5);
  EXPECT_EQ(shape_array[1], 6);
  EXPECT_EQ(shape_array[2], 7);
  EXPECT_EQ(shape_array[3], 8);

  // 跳过构造
  Shape original = {1, 2, 3, 4, 5};
  Shape shape_skip(original, 2);
  // 测试维度数量
  EXPECT_EQ(shape_skip.ndim(), 4);
  // 测试各个维度大小
  EXPECT_EQ(shape_skip[0], 1);
  EXPECT_EQ(shape_skip[1], 2);
  EXPECT_EQ(shape_skip[2], 4);
  EXPECT_EQ(shape_skip[3], 5);
}

TEST_F(test_shape, element_access) {
  std::cout << "Testing element access..." << std::endl;
  Shape shape = {10, 20, 30, 40, 50};
  // 测试operator[]
  EXPECT_EQ(shape[0], 10);
  EXPECT_EQ(shape[2], 30);
  EXPECT_EQ(shape[4], 50);
  // 测试size方法
  EXPECT_EQ(shape.size(1), 20);
  EXPECT_EQ(shape.size(3), 40);
  std::cout << "Element access works correctly" << std::endl;
}

TEST_F(test_shape, dsize) {
  std::cout << "Testing dsize..." << std::endl;
  // 测试空形状
  Shape empty_shape;
  EXPECT_EQ(empty_shape.dsize(), 0);

  // 测试一维形状
  Shape shape_1d = {5};
  EXPECT_EQ(shape_1d.dsize(), 5);

  // 测试二维形状
  Shape shape_2d = {3, 4};
  EXPECT_EQ(shape_2d.dsize(), 12);

  // 测试三维形状
  Shape shape_3d = {2, 3, 4};
  EXPECT_EQ(shape_3d.dsize(), 24);

  // 测试高维形状
  Shape shape_4d = {2, 2, 2, 2};
  EXPECT_EQ(shape_4d.dsize(), 16);
  std::cout << "Dsize works correctly" << std::endl;
}

TEST_F(test_shape, subsize) {
  std::cout << "Testing subsize..." << std::endl;
  Shape shape = {2, 3, 4, 5};

  // 测试完整子尺寸
  EXPECT_EQ(shape.subsize(0), 120); // 2*3*4*5
  EXPECT_EQ(shape.subsize(1), 60);  // 3*4*5
  EXPECT_EQ(shape.subsize(2), 20);  // 4*5
  EXPECT_EQ(shape.subsize(3), 5);   // 5

  // 测试范围子尺寸
  EXPECT_EQ(shape.subsize(0, 2), 6);   // 2*3
  EXPECT_EQ(shape.subsize(1, 3), 12);  // 3*4
  EXPECT_EQ(shape.subsize(2, 4), 20);  // 4*5
  EXPECT_EQ(shape.subsize(0, 4), 120); // 2*3*4*5
  std::cout << "Subsize works correctly" << std::endl;
}

TEST_F(test_shape, comparison_operators) {
  std::cout << "Testing comparison operators..." << std::endl;
  Shape shape1 = {1, 2, 3};
  Shape shape2 = {1, 2, 3};
  Shape shape3 = {4, 5, 6};
  Shape shape4 = {1, 2};
  Shape shape5; // 空形状

  // 测试相等
  EXPECT_TRUE(shape1 == shape2);
  EXPECT_TRUE(shape5 == Shape{});

  // 测试不等
  EXPECT_TRUE(shape1 != shape3);
  EXPECT_TRUE(shape1 != shape4);
  EXPECT_TRUE(shape1 != shape5);
  EXPECT_TRUE(shape5 != shape1);
  std::cout << "Comparison operators work correctly" << std::endl;
}

TEST_F(test_shape, bounds_checking) {
  std::cout << "Testing bounds checking..." << std::endl;
  Shape shape = {1, 2, 3};

  // 测试有效范围内的访问
  EXPECT_NO_THROW((void)shape.size(0));
  EXPECT_NO_THROW((void)shape.size(1));
  EXPECT_NO_THROW((void)shape.size(2));

  // 测试subsize方法的有效范围
  EXPECT_NO_THROW((void)shape.subsize(0));
  EXPECT_NO_THROW((void)shape.subsize(1));
  EXPECT_NO_THROW((void)shape.subsize(2));
  EXPECT_NO_THROW((void)shape.subsize(0, 3));
  EXPECT_NO_THROW((void)shape.subsize(1, 3));
  EXPECT_NO_THROW((void)shape.subsize(2, 3));

  std::cout << "Bounds checking works correctly" << std::endl;
}

TEST_F(test_shape, output_stream) {
  std::cout << "Testing output stream..." << std::endl;
  Shape empty_shape;
  Shape shape_1d = {5};
  Shape shape_2d = {3, 4};
  Shape shape_3d = {2, 3, 4};

  // 测试输出格式
  std::ostringstream oss;
  oss << empty_shape;
  EXPECT_EQ(oss.str(), "()");

  oss.str("");
  oss << shape_1d;
  EXPECT_EQ(oss.str(), "(5)");

  oss.str("");
  oss << shape_2d;
  EXPECT_EQ(oss.str(), "(3, 4)");

  oss.str("");
  oss << shape_3d;
  EXPECT_EQ(oss.str(), "(2, 3, 4)");
  std::cout << "Output stream works correctly" << std::endl;
}

TEST_F(test_shape, conversion_operator) {
  std::cout << "Testing conversion operator..." << std::endl;
  Shape shape = {2, 3, 4};

  // 测试转换为IndexArray
  const auto &dims = static_cast<const myutils::IndexArray &>(shape);
  EXPECT_EQ(dims.size(), 3);
  EXPECT_EQ(dims[0], 2);
  EXPECT_EQ(dims[1], 3);
  EXPECT_EQ(dims[2], 4);
  std::cout << "Conversion operator works correctly" << std::endl;
}

} // namespace mytensor::mytest
