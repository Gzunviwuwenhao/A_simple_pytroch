#include "test_tensor.h"
#include "array.hpp"
#include "function.h"
#include "shape.h"
#include "storage.h"
#include "tensor.h"
#include "tensor_impl.h"

#include <gtest/gtest.h>
#include <initializer_list>
#include <iostream>
#include <ostream>
#include <utility>

namespace mytensor {
namespace mytest {
TEST_F(test_tensor, constructor_test) {
  std::cout << "First test: "
            << "Testing Tensor default constructor..." << std::endl;
  Tensor tensor_def;
  // 默认构造的tensor为空指针
  EXPECT_EQ(tensor_def.get_ptr(), nullptr);
  std::cout << "Testing Tensor constructor with storage, shape and "
               "stride..."
            << std::endl;
  // 创建存储
  Storage storage(6); // 6个元素
  storage.fill(1.0f); // 填充值为1.0

  // 创建shape和stride
  Shape shape{2, 3}; // 2x3矩阵

  IndexArray stride{3, 1}; // 行优先布局

  Tensor tensor(storage, shape, stride);

  std::cout << tensor << std::endl;
  EXPECT_EQ(tensor.ndim(), 2);
  EXPECT_EQ(tensor.size(0), 2);
  EXPECT_EQ(tensor.size(1), 3);
  std::cout << "Two-dimensional tensor verification successful"
            << std::endl;
  std::cout << "create and verify a three-dimensional tensor..."
            << std::endl;
  Storage storage_3(24); // 9个元素
  storage_3.fill(2.0f);
  // 创建shape和stride
  Shape shape_3{2, 3, 4};        // 2x3矩阵
  IndexArray stride_3{12, 4, 1}; // 行优先布局
  Tensor tensor_3(storage_3, shape_3, stride_3);
  std::cout << tensor_3 << std::endl;
  EXPECT_EQ(tensor_3.ndim(), 3);
  EXPECT_EQ(tensor_3.size(0), 2);
  EXPECT_EQ(tensor_3.size(1), 3);
  EXPECT_EQ(tensor_3.size(2), 4);
  std::cout << "Three-dimensional tensor verification successful"
            << std::endl;
  //
}

TEST_F(test_tensor, constructor_with_data_and_shape) {
  std::cout
      << "Testing Tensor constructor with data pointer and shape..."
      << std::endl;

  // 创建测试数据
  data_t data[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f};
  Shape shape{2, 3}; // 2x3矩阵

  Tensor tensor(static_cast<data_t *>(data), shape);

  EXPECT_EQ(tensor.ndim(), 2);
  EXPECT_EQ(tensor.size(0), 2);
  EXPECT_EQ(tensor.size(1), 3);
}

TEST_F(test_tensor, ndim_function) {
  std::cout << "Testing Tensor ndim function..." << std::endl;

  // 测试不同维度的tensor
  data_t data1[] = {1.0f};
  Shape shape1{1};
  Tensor tensor1(static_cast<data_t *>(data1), shape1);
  EXPECT_EQ(tensor1.ndim(), 1);

  data_t data2[] = {1.0f, 2.0f, 3.0f, 4.0f};
  Shape shape2{2, 2};
  Tensor tensor2(static_cast<data_t *>(data2), shape2);
  EXPECT_EQ(tensor2.ndim(), 2);

  data_t data3[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f};
  Shape shape3{1, 2, 3};
  Tensor tensor3(static_cast<data_t *>(data3), shape3);
  EXPECT_EQ(tensor3.ndim(), 3);
}

TEST_F(test_tensor, size_function_with_index) {
  std::cout << "Testing Tensor size function with index..."
            << std::endl;

  data_t data[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f};
  Shape shape{2, 3}; // 2x3矩阵

  Tensor tensor(static_cast<data_t *>(data), shape);

  EXPECT_EQ(tensor.size(0), 2); // 第一维大小
  EXPECT_EQ(tensor.size(1), 3); // 第二维大小
}

TEST_F(test_tensor, size_function_without_index) {
  std::cout << "Testing Tensor size function without index..."
            << std::endl;

  data_t data[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f};
  Shape shape{2, 3}; // 2x3矩阵

  Tensor tensor(static_cast<data_t *>(data), shape);
  const Shape &returned_shape = tensor.size();

  EXPECT_EQ(returned_shape.ndim(), 2);
  EXPECT_EQ(returned_shape[0], 2);
  EXPECT_EQ(returned_shape[1], 3);
}

TEST_F(test_tensor, single_element_tensor) {
  std::cout << "Testing single element tensor..." << std::endl;

  data_t data[] = {42.0f};
  Shape shape{1};

  Tensor tensor(static_cast<data_t *>(data), shape);

  EXPECT_EQ(tensor.ndim(), 1);
  EXPECT_EQ(tensor.size(0), 1);
}

TEST_F(test_tensor, three_dimensional_tensor) {
  std::cout << "Testing three-dimensional tensor..." << std::endl;

  data_t data[24]; // 2x3x4 tensor
  for (int i = 0; i < 24; ++i) {
    data[i] = static_cast<data_t>(i);
  }

  Shape shape{2, 3, 4};

  Tensor tensor(static_cast<data_t *>(data), shape);

  EXPECT_EQ(tensor.ndim(), 3);
  EXPECT_EQ(tensor.size(0), 2);
  EXPECT_EQ(tensor.size(1), 3);
  EXPECT_EQ(tensor.size(2), 4);
}

TEST_F(test_tensor, element_access) {
  std::cout << "Testing element access..." << std::endl;

  // 创建2x3张量并通过数据指针初始化
  data_t data[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f};
  Shape shape({2, 3});
  Tensor tensor(static_cast<data_t *>(data), shape);

  // 测试通过Tensor类的operator()访问元素
  EXPECT_EQ(tensor(0, 0), 1.0f);
  EXPECT_EQ(tensor(0, 1), 2.0f);
  EXPECT_EQ(tensor(0, 2), 3.0f);
  EXPECT_EQ(tensor(1, 0), 4.0f);
  EXPECT_EQ(tensor(1, 1), 5.0f);
  EXPECT_EQ(tensor(1, 2), 6.0f);

  std::cout << "Element access works correctly" << std::endl;
}

TEST_F(test_tensor, bounds_checking) {
  std::cout << "Testing bounds checking..." << std::endl;

  Shape shape({2, 3});
  Tensor tensor(shape);

  // 测试有效访问
  EXPECT_NO_THROW((void)tensor(0, 0));
  EXPECT_NO_THROW((void)tensor(1, 2));

  std::cout << "Bounds checking works correctly" << std::endl;
}

TEST_F(test_tensor, contiguous_check) {
  std::cout << "Testing contiguous check..." << std::endl;

  // 创建连续张量
  Shape shape1({2, 3});
  Tensor tensor1(shape1);
  EXPECT_TRUE(tensor1.is_contiguous());

  std::cout << "Contiguous check works correctly" << std::endl;
}

TEST_F(test_tensor, slice_operation) {
  std::cout << "Testing slice operation..." << std::endl;

  // 创建3x4张量并通过数据指针初始化
  data_t data[] = {1.0f, 2.0f, 3.0f, 4.0f,  5.0f,  6.0f,
                   7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f};
  Shape shape({3, 4});
  Tensor tensor(static_cast<data_t *>(data), shape);

  // 测试切片操作
  auto slice1 = tensor.slice(1); // 在第0维切片
  EXPECT_EQ(slice1.ndim(), 1);
  EXPECT_EQ(slice1.size(0), 4);
  EXPECT_EQ((slice1)(0), 5.0f);
  EXPECT_EQ((slice1)(1), 6.0f);
  EXPECT_EQ((slice1)(2), 7.0f);
  EXPECT_EQ((slice1)(3), 8.0f);

  // 测试范围切片
  auto slice2 = tensor.slice(1, 3, 0); // 在第0维切片，从索引1到3
  EXPECT_EQ(slice2.ndim(), 2);
  EXPECT_EQ(slice2.size(0), 2);
  EXPECT_EQ(slice2.size(1), 4);

  std::cout << "Slice operation works correctly" << std::endl;
}

TEST_F(test_tensor, transpose_operation) {
  std::cout << "Testing transpose operation..." << std::endl;

  // 创建2x3张量并通过数据指针初始化
  data_t data[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f};
  Shape shape({2, 3});
  Tensor tensor(static_cast<data_t *>(data), shape);

  // 测试转置操作
  auto transposed = tensor.transpose(0, 1);
  EXPECT_EQ(transposed.ndim(), 2);
  EXPECT_EQ(transposed.size(0), 3);
  EXPECT_EQ(transposed.size(1), 2);

  // 检查转置后的数据
  EXPECT_EQ(transposed(0, 0), 1.0f);
  EXPECT_EQ(transposed(0, 1), 4.0f);
  EXPECT_EQ(transposed(1, 0), 2.0f);
  EXPECT_EQ(transposed(1, 1), 5.0f);
  EXPECT_EQ(transposed(2, 0), 3.0f);
  EXPECT_EQ(transposed(2, 1), 6.0f);

  std::cout << "Transpose operation works correctly" << std::endl;
}

TEST_F(test_tensor, view_operation) {
  std::cout << "Testing view operation..." << std::endl;

  // 创建2x3张量并通过数据指针初始化
  data_t data[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f};
  Shape original_shape({2, 3});
  Tensor tensor(static_cast<data_t *>(data), original_shape);

  // 测试视图操作
  Shape new_shape({3, 2});
  auto viewed = tensor.view(new_shape);
  EXPECT_EQ(viewed.ndim(), 2);
  EXPECT_EQ(viewed.size(0), 3);
  EXPECT_EQ(viewed.size(1), 2);

  // 检查视图数据
  EXPECT_EQ(viewed(0, 0), 1.0f);
  EXPECT_EQ(viewed(0, 1), 2.0f);
  EXPECT_EQ(viewed(1, 0), 3.0f);
  EXPECT_EQ(viewed(1, 1), 4.0f);
  EXPECT_EQ(viewed(2, 0), 5.0f);
  EXPECT_EQ(viewed(2, 1), 6.0f);

  std::cout << "View operation works correctly" << std::endl;
}

TEST_F(test_tensor, squeeze_unsqueeze) {
  std::cout << "Testing squeeze and unsqueeze operations..."
            << std::endl;

  // 创建1x3张量并通过数据指针初始化
  data_t data[] = {1.0f, 2.0f, 3.0f};
  Shape shape1({1, 3});
  Tensor tensor1(static_cast<data_t *>(data), shape1);

  // 测试压缩操作
  auto squeezed = tensor1.squeeze();
  EXPECT_EQ(squeezed.ndim(), 1);
  EXPECT_EQ(squeezed.size(0), 3);
  EXPECT_EQ(squeezed(0), 1.0f);
  EXPECT_EQ(squeezed(1), 2.0f);
  EXPECT_EQ(squeezed(2), 3.0f);

  // 测试扩展操作
  auto unsqueezed = squeezed.unsqueeze(0);
  EXPECT_EQ(unsqueezed.ndim(), 2);
  EXPECT_EQ(unsqueezed.size(0), 1);
  EXPECT_EQ(unsqueezed.size(1), 3);

  std::cout << "Squeeze and unsqueeze operations work correctly"
            << std::endl;
}

TEST_F(test_tensor, move_semantics) {
  std::cout << "Testing move semantics..." << std::endl;

  // 创建2x2张量并通过数据指针初始化
  data_t data[] = {1.0f, 2.0f, 3.0f, 4.0f};
  Shape shape({2, 2});
  Tensor original(static_cast<data_t *>(data), shape);

  // 测试移动构造函数
  Tensor moved(std::move(original));
  EXPECT_EQ(moved.ndim(), 2);
  EXPECT_EQ(moved.size(0), 2);
  EXPECT_EQ(moved.size(1), 2);

  // 测试移动赋值运算符
  Tensor another(Shape({1, 1}));
  another = std::move(moved);
  EXPECT_EQ(another.ndim(), 2);
  EXPECT_EQ(another.size(0), 2);
  EXPECT_EQ(another.size(1), 2);

  std::cout << "Move semantics work correctly" << std::endl;
}

TEST_F(test_tensor, scalar_conversion) {
  std::cout << "Testing scalar conversion..." << std::endl;

  // 创建标量张量并通过数据指针初始化
  data_t data[] = {42.5f};
  Shape scalar_shape({1});
  Tensor scalar_tensor(static_cast<data_t *>(data), scalar_shape);

  // 测试item()方法
  data_t scalar_value = scalar_tensor.item();
  EXPECT_EQ(scalar_value, 42.5f);

  std::cout << "Scalar conversion works correctly" << std::endl;
}

TEST_F(test_tensor, stride_and_offset) {
  std::cout << "Testing stride and offset..." << std::endl;

  Shape shape({2, 3});
  Tensor tensor(shape);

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
TEST_F(test_tensor, eye) {
  std::cout << "Testing eye..." << std::endl;
  // 创建单位矩阵
  index_t size = 3;
  Tensor delta = mytensor::eye(size);
  std::cout << delta << std::endl;
  Tensor delta_veiw1 = delta.view({3, 3, 1, 1});
  Tensor delta_veiw2 = delta.view({1, 1, 3, 3});
  Tensor delta_veiw3 = delta.view({3, 1, 3, 1});
  Tensor delta_veiw4 = delta.view({1, 3, 1, 3});
  Tensor delta_veiw5 = delta.view({3, 1, 1, 3});
  Tensor delta_veiw6 = delta.view({1, 3, 3, 1});
  Tensor delta4_res1 = delta_veiw1 * delta_veiw2;
  Tensor delta4_res2 = delta_veiw3 * delta_veiw4;
  Tensor delta4_res3 = delta_veiw5 * delta_veiw6;
  index_t i = 0, j = 0, k = 0, l = 0;
  for (; i < size; i++) {
    for (; j < size; j++) {
      for (; k < size; k++) {
        for (; l < size; l++) {
          data_t val1 = delta(i, j) * delta(k, l);
          data_t val2 = delta(i, k) * delta(j, l);
          data_t val3 = delta(i, l) * delta(j, k);
          EXPECT_EQ(delta4_res1(i, j, k, l), val1);
          EXPECT_EQ(delta4_res2(i, j, k, l), val2);
          EXPECT_EQ(delta4_res3(i, j, k, l), val3);
        }
      }
    }
  }
}
} // namespace mytest

} // namespace mytensor
