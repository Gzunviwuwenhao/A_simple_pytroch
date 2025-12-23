#ifndef UMAT_UMAT_FUNC_H
#define UMAT_UMAT_FUNC_H
// base_config.h
#if defined(__has_include)
#if __has_include("base_config.h") // 开发环境路径（当前目录）
#include "base_config.h"
#elif __has_include("utils/base_config.h") // 安装环境路径
#include "utils/base_config.h"
#elif __has_include("include/utils/base_config.h") // 其他可能的路径
#include "include/utils/base_config.h"
#else
#error "Cannot find base_config.h"
#endif
#else
#include "base_config.h" // 回退方案
#endif
// tensor.h
#if defined(__has_include)
#if __has_include("tensor.h") // 开发环境路径（当前目录）
#include "tensor.h"
#elif __has_include("tensor/tensor.h") // 安装环境路径
#include "tensor/tensor.h"
#elif __has_include("../../tensor/include/tensor.h") // 其他可能的路径zai
#include "../../tensor/include/tensor.h"
#else
#error "Cannot find tensor.h"
#endif
#else
#include "tensor.h" // 回退方案
#endif
// shape.h
#if defined(__has_include)
#if __has_include("shape.h") // 开发环境路径（当前目录）
#include "shape.h"
#elif __has_include("tensor/shape.h") // 安装环境路径
#include "tensor/shape.h"
#elif __has_include("../../tensor/include/shape.h") // 其他可能的路径
#include "../../tensor/include/shape.h"
#else
#error "Cannot find shape.h"
#endif
#else
#include "shape.h" // 回退方案
#endif
using namespace mytensor;

namespace myumat {
using data_t = myutils::data_t;
auto convert_stress_to_tensor(data_t *data, int size) -> Tensor {
  Shape shape = {3, 3};

  if (size == 3) {
    data_t temp0[9] = {-data[0], -data[2], 0.f, -data[2], -data[1], 0.f, 0.f, 0.f, 0.f};
    return {static_cast<data_t *>(temp0), shape};
  } else if (size == 4) {
    data_t temp1[9] = {-data[0], -data[3], 0.f, -data[3], -data[1], 0.f, 0.f, 0.f, -data[2]};
    return {static_cast<data_t *>(temp1), shape};
  } else {
    data_t temp2[9] = {-data[0], -data[3], -data[4], -data[3], -data[1],
                       -data[5], -data[4], -data[5], -data[2]};
    return {static_cast<data_t *>(temp2), shape};
  }
}
auto convert_strain_to_tensor(data_t *data, int size) -> Tensor {
  Shape shape = {3, 3};
  double two = 2.0f;
  if (size == 3) {
    data_t temp0[9] = {-data[0], -data[2] / two, 0.f, -data[2] / two, -data[1], 0.f, 0.f, 0.f, 0.f};
    return {static_cast<data_t *>(temp0), shape};
  } else if (size == 4) {
    data_t temp1[9] = {-data[0], -data[3] / two, 0.f, -data[3] / two, -data[1], 0.f, 0.f,
                       0.f,      -data[2]};
    return {static_cast<data_t *>(temp1), shape};
  } else {
    data_t temp2[9] = {-data[0],       -data[3] / two, -data[4] / two, -data[3] / two, -data[1],
                       -data[5] / two, -data[4] / two, -data[5] / two, -data[2]};
    return {static_cast<data_t *>(temp2), shape};
  }
}
} // namespace myumat

#endif // UMAT_UMAT_FUNC_H
