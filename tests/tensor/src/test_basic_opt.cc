#include "array.hpp"
#include "exp.hpp"
#include "function.h"
#include "shape.h"
#include "storage.h"
#include "tensor.h"
#include "tensor_impl.h"
#include "tensorarray.h"
#include "test_tensor.h"
#include <gtest/gtest.h>
#include <iostream>

namespace mytensor {
namespace mytest {
TEST_F(test_tensor, basic_operator) {
  std::cout << "Testing basic operator..." << std::endl;
  data_t data1[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f};
  data_t data2[] = {1.0f, 2.0f, 3.0f};
  // 3x3矩阵
  Tensor t1(static_cast<data_t *>(data1), {3, 3});
  Tensor t2(static_cast<data_t *>(data2), {3, 1});
  std::cout << "tensor1 : " << std::endl;
  std::cout << t1 << std::endl;
  std::cout << "tensor2 : " << std::endl;
  std::cout << t2 << std::endl;
  auto t3 = t1 + t2;
  // std::cout << "tensor3 : " << std::endl;
  // std::cout << t3 << std::endl;
  myexp::ExpList<TensorImpl> list{t1, t2};
  auto t4 = myexp::einsum("ijkl, kl->ij", list);
}
// TEST_F(test_tensor, tensor_dot) {
//   std::cout << "Testing tensor dot..." << std::endl;
//   data_t data1[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f};
//   data_t data2[] = {1.0f, 2.0f, 3.0f};
//   // 3x3矩阵
//   Tensor t1(static_cast<data_t *>(data1), {3, 3});
//   Tensor t2(static_cast<data_t *>(data2), {3, 1});
// }
} // namespace mytest

} // namespace mytensor