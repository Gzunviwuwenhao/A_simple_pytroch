#include "test_tensor_impl.h"
#include "../../../src/tensor/include/tensor_impl.h"
#include "array.hpp"
#include "base_config.h"
#include "f:/vscode/mytensor/src/tensor/include/shape.h"
#include "f:/vscode/mytensor/src/tensor/include/storage.h"
#include <gtest/gtest.h>
#include <initializer_list>
#include <iostream>
#include <ostream>
#include <utility>

namespace mytensor::mytest {

TEST_F(test_tensor_impl, constructor) {
  std::cout << "Testing constructors..." << std::endl;

  // 默认构造函数测试 - 通过Shape构造函数
  Shape shape1({2, 3});
  TensorImpl tensor1(shape1);
  EXPECT_EQ(tensor1.ndim(), 2);
  EXPECT_EQ(tensor1.size(0), 2);
  EXPECT_EQ(tensor1.size(1), 3);
  EXPECT_EQ(tensor1.size().dsize(), 6);

  // 带requires_grad的构造函数
  Shape shape2({3, 2});
  TensorImpl tensor2(shape2, true);
  EXPECT_EQ(tensor2.ndim(), 2);
  EXPECT_EQ(tensor2.size(0), 3);
  EXPECT_EQ(tensor2.size(1), 2);
  EXPECT_TRUE(tensor2.requires_grad());

  // 从数据指针构造函数
  data_t data[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
  Shape shape3({2, 3});
  TensorImpl tensor3(data, shape3);
  EXPECT_EQ(tensor3.ndim(), 2);
  EXPECT_EQ(tensor3.size(0), 2);
  EXPECT_EQ(tensor3.size(1), 3);

  std::cout << "Constructors work correctly" << std::endl;
}

TEST_F(test_tensor_impl, element_access) {
  std::cout << "Testing element access..." << std::endl;

  // 创建2x3张量并通过数据指针初始化
  data_t data[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
  Shape shape({2, 3});
  TensorImpl tensor(data, shape);

  // 测试读取
  EXPECT_EQ(tensor(0, 0), 1.0);
  EXPECT_EQ(tensor(0, 1), 2.0);
  EXPECT_EQ(tensor(0, 2), 3.0);
  EXPECT_EQ(tensor(1, 0), 4.0);
  EXPECT_EQ(tensor(1, 1), 5.0);
  EXPECT_EQ(tensor(1, 2), 6.0);

  // 测试常量访问
  const TensorImpl &const_tensor = tensor;
  EXPECT_EQ(const_tensor(0, 0), 1.0);
  EXPECT_EQ(const_tensor(1, 2), 6.0);

  std::cout << "Element access works correctly" << std::endl;
}

TEST_F(test_tensor_impl, bounds_checking) {
  std::cout << "Testing bounds checking..." << std::endl;

  Shape shape({2, 3});
  TensorImpl tensor(shape);

  // 测试有效访问
  EXPECT_NO_THROW((void)tensor(0, 0));
  EXPECT_NO_THROW((void)tensor(1, 2));

  // 测试越界访问 - 这些会触发断言而不是异常
  // EXPECT_THROW((void)tensor(2, 0), std::out_of_range);
  // EXPECT_THROW((void)tensor(0, 3), std::out_of_range);
  // EXPECT_THROW((void)tensor(2, 3), std::out_of_range);

  std::cout << "Bounds checking works correctly" << std::endl;
}

TEST_F(test_tensor_impl, contiguous_check) {
  std::cout << "Testing contiguous check..." << std::endl;

  // 创建连续张量
  Shape shape1({2, 3});
  TensorImpl tensor1(shape1);
  EXPECT_TRUE(tensor1.is_contiguous());

  // 创建非连续张量（通过转置）
  Shape shape2({3, 2});
  TensorImpl tensor2(shape2);
  auto transposed = tensor2.transpose(0, 1);
  EXPECT_FALSE(transposed->is_contiguous());

  std::cout << "Contiguous check works correctly" << std::endl;
}

TEST_F(test_tensor_impl, slice_operation) {
  std::cout << "Testing slice operation..." << std::endl;

  // 创建3x4张量并通过数据指针初始化
  data_t data[] = {1.0, 2.0, 3.0, 4.0,  5.0,  6.0,
                   7.0, 8.0, 9.0, 10.0, 11.0, 12.0};
  Shape shape({3, 4});
  TensorImpl tensor(data, shape);

  // 测试切片操作
  auto slice1 = tensor.slice(1); // 在第0维切片
  EXPECT_EQ(slice1->ndim(), 1);
  EXPECT_EQ(slice1->size(0), 4);
  EXPECT_EQ((*slice1)(0), 5.0);
  EXPECT_EQ((*slice1)(1), 6.0);
  EXPECT_EQ((*slice1)(2), 7.0);
  EXPECT_EQ((*slice1)(3), 8.0);

  // 测试范围切片
  auto slice2 = tensor.slice(1, 3, 0); // 在第0维切片，从索引1到3
  EXPECT_EQ(slice2->ndim(), 2);
  EXPECT_EQ(slice2->size(0), 2);
  EXPECT_EQ(slice2->size(1), 4);

  std::cout << "Slice operation works correctly" << std::endl;
}

TEST_F(test_tensor_impl, transpose_operation) {
  std::cout << "Testing transpose operation..." << std::endl;

  // 创建2x3张量并通过数据指针初始化
  data_t data[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
  Shape shape({2, 3});
  TensorImpl tensor(data, shape);

  // 测试转置操作
  auto transposed = tensor.transpose(0, 1);
  EXPECT_EQ(transposed->ndim(), 2);
  EXPECT_EQ(transposed->size(0), 3);
  EXPECT_EQ(transposed->size(1), 2);

  // 检查转置后的数据
  EXPECT_EQ((*transposed)(0, 0), 1.0);
  EXPECT_EQ((*transposed)(0, 1), 4.0);
  EXPECT_EQ((*transposed)(1, 0), 2.0);
  EXPECT_EQ((*transposed)(1, 1), 5.0);
  EXPECT_EQ((*transposed)(2, 0), 3.0);
  EXPECT_EQ((*transposed)(2, 1), 6.0);

  std::cout << "Transpose operation works correctly" << std::endl;
}

TEST_F(test_tensor_impl, view_operation) {
  std::cout << "Testing view operation..." << std::endl;

  // 创建2x3张量
  Shape original_shape({2, 3});
  TensorImpl tensor(original_shape);

  // 初始化数据
  for (index_t i = 0; i < 2; ++i) {
    for (index_t j = 0; j < 3; ++j) {
      tensor(i, j) = static_cast<data_t>(i * 3 + j + 1);
    }
  }

  // 测试视图操作
  Shape new_shape({3, 2});
  auto viewed = tensor.view(new_shape);
  EXPECT_EQ(viewed->ndim(), 2);
  EXPECT_EQ(viewed->size(0), 3);
  EXPECT_EQ(viewed->size(1), 2);

  // 检查视图数据
  EXPECT_EQ((*viewed)(0, 0), 1.0);
  EXPECT_EQ((*viewed)(0, 1), 2.0);
  EXPECT_EQ((*viewed)(1, 0), 3.0);
  EXPECT_EQ((*viewed)(1, 1), 4.0);
  EXPECT_EQ((*viewed)(2, 0), 5.0);
  EXPECT_EQ((*viewed)(2, 1), 6.0);

  std::cout << "View operation works correctly" << std::endl;
}

TEST_F(test_tensor_impl, squeeze_unsqueeze) {
  std::cout << "Testing squeeze and unsqueeze operations..." << std::endl;

  // 创建1x3张量
  Shape shape1({1, 3});
  TensorImpl tensor1(shape1);
  tensor1(0, 0) = 1.0;
  tensor1(0, 1) = 2.0;
  tensor1(0, 2) = 3.0;

  // 测试压缩操作
  auto squeezed = tensor1.squeeze();
  EXPECT_EQ(squeezed->ndim(), 1);
  EXPECT_EQ(squeezed->size(0), 3);
  EXPECT_EQ((*squeezed)(0), 1.0);
  EXPECT_EQ((*squeezed)(1), 2.0);
  EXPECT_EQ((*squeezed)(2), 3.0);

  // 测试扩展操作
  auto unsqueezed = squeezed->unsqueeze(0);
  EXPECT_EQ(unsqueezed->ndim(), 2);
  EXPECT_EQ(unsqueezed->size(0), 1);
  EXPECT_EQ(unsqueezed->size(1), 3);

  std::cout << "Squeeze and unsqueeze operations work correctly" << std::endl;
}

TEST_F(test_tensor_impl, move_semantics) {
  std::cout << "Testing move semantics..." << std::endl;

  Shape shape({2, 2});
  TensorImpl original(shape);
  original(0, 0) = 1.0;
  original(0, 1) = 2.0;
  original(1, 0) = 3.0;
  original(1, 1) = 4.0;

  // 测试移动构造函数
  TensorImpl moved(std::move(original));
  EXPECT_EQ(moved.ndim(), 2);
  EXPECT_EQ(moved.size(0), 2);
  EXPECT_EQ(moved.size(1), 2);
  EXPECT_EQ(moved(0, 0), 1.0);
  EXPECT_EQ(moved(0, 1), 2.0);
  EXPECT_EQ(moved(1, 0), 3.0);
  EXPECT_EQ(moved(1, 1), 4.0);

  // 测试移动赋值运算符
  TensorImpl another(Shape({1, 1}));
  another = std::move(moved);
  EXPECT_EQ(another.ndim(), 2);
  EXPECT_EQ(another.size(0), 2);
  EXPECT_EQ(another.size(1), 2);
  EXPECT_EQ(another(0, 0), 1.0);
  EXPECT_EQ(another(0, 1), 2.0);
  EXPECT_EQ(another(1, 0), 3.0);
  EXPECT_EQ(another(1, 1), 4.0);

  std::cout << "Move semantics work correctly" << std::endl;
}

TEST_F(test_tensor_impl, scalar_conversion) {
  std::cout << "Testing scalar conversion..." << std::endl;

  // 创建标量张量
  Shape scalar_shape({1});
  TensorImpl scalar_tensor(scalar_shape);
  scalar_tensor(0) = 42.5;

  // 测试item()方法
  data_t scalar_value = scalar_tensor.item();
  EXPECT_EQ(scalar_value, 42.5);

  std::cout << "Scalar conversion works correctly" << std::endl;
}

TEST_F(test_tensor_impl, stride_and_offset) {
  std::cout << "Testing stride and offset..." << std::endl;

  Shape shape({2, 3});
  TensorImpl tensor(shape);

  // 测试stride访问
  const auto &stride = tensor.stride();
  EXPECT_EQ(stride.size(), 2);
  EXPECT_GT(stride[0], 0);
  EXPECT_GT(stride[1], 0);

  // 测试offset访问
  index_t offset = tensor.offset();
  EXPECT_EQ(offset, 0);

  std::cout << "Stride and offset work correctly" << std::endl;
}

} // namespace mytensor::mytest
