#include "function.h"
#include "shape.h"
#include "storage.h"
#include "tensor.h"
#include "test_tensor.h"

#include <gtest/gtest.h>
#include <iostream>

namespace mytensor {
namespace mytest {

using namespace myexp;

TEST_F(test_tensor, trace_operator) {
  std::cout << "Testing trace operator..." << std::endl;

  // 测试 3x3 矩阵的迹
  data_t data1[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f,
                    6.0f, 7.0f, 8.0f, 9.0f};
  Tensor t1(static_cast<data_t *>(data1), {3, 3});

  std::cout << "Matrix t1:" << std::endl;
  std::cout << t1 << std::endl;

  // 计算迹
  Tensor trace_result = trace(t1);

  // 验证迹的结果是标量（维度为0）
  EXPECT_EQ(trace_result.ndim(), 0);

  // 验证迹的值：1 + 5 + 9 = 15
  IndexArray empty_inds{};
  data_t trace_value = trace_result.eval(empty_inds);
  std::cout << "Trace result: " << trace_value << std::endl;
  EXPECT_FLOAT_EQ(trace_value, 15.0f);
}

TEST_F(test_tensor, trace_operator_2x2) {
  std::cout << "Testing trace operator with 2x2 matrix..."
            << std::endl;

  // 测试 2x2 矩阵的迹
  data_t data2[] = {2.0f, 3.0f, 4.0f, 5.0f};
  Tensor t2(static_cast<data_t *>(data2), {2, 2});

  std::cout << "Matrix t2:" << std::endl;
  std::cout << t2 << std::endl;

  // 计算迹
  Tensor trace_result = trace(t2);

  // 验证迹的结果是标量（维度为0）
  EXPECT_EQ(trace_result.ndim(), 0);

  // 验证迹的值：2 + 5 = 7
  IndexArray empty_inds{};
  data_t trace_value = trace_result.eval(empty_inds);
  std::cout << "Trace result: " << trace_value << std::endl;
  EXPECT_FLOAT_EQ(trace_value, 7.0f);
}

TEST_F(test_tensor, trace_operator_non_square) {
  std::cout << "Testing trace operator with non-square matrix..."
            << std::endl;

  // 测试非方阵的迹（3x2 矩阵）
  data_t data3[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f};
  Tensor t3(static_cast<data_t *>(data3), {3, 2});

  std::cout << "Matrix t3:" << std::endl;
  std::cout << t3 << std::endl;

  // 计算迹
  Tensor trace_result = trace(t3);

  // 验证迹的结果是标量（维度为0）
  EXPECT_EQ(trace_result.ndim(), 0);

  // 验证迹的值：1 + 5 = 6（取最小维度的对角线）
  IndexArray empty_inds{};
  data_t trace_value = trace_result.eval(empty_inds);
  std::cout << "Trace result: " << trace_value << std::endl;
  EXPECT_FLOAT_EQ(trace_value, 6.0f);
}

TEST_F(test_tensor, trace_operator_shape_validation) {
  std::cout << "Testing trace operator shape validation..."
            << std::endl;

  // 测试迹操作符的形状计算
  data_t data4[] = {1.0f, 2.0f, 3.0f, 4.0f};
  Tensor t4(static_cast<data_t *>(data4), {2, 2});

  // 验证迹操作符的维度计算
  EXPECT_EQ(opt::Trace::ndim(t4), 0);

  // 验证迹操作符的形状计算
  mytensor::Shape result_shape = opt::Trace::size(t4);
  EXPECT_EQ(result_shape.ndim(), 0);

  std::cout << "Original matrix shape: " << t4.size() << std::endl;
  std::cout << "Trace result shape: " << result_shape << std::endl;
}

} // namespace mytest
} // namespace mytensor
