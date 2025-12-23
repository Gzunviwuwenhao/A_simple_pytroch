#ifndef UMAT_MATERIAL_CONFIG_H
#define UMAT_MATERIAL_CONFIG_H
#include "base_config.h"
#include "tensor.h"
namespace myumat {
using namespace myutils;
using namespace mytensor;
constexpr data_t G0 = 125.0f;
constexpr data_t nu = 0.2f;
constexpr data_t Pa = 101.325f;
constexpr data_t tenso = 1e-2;
const Tensor delta = mytensor::eye(3);
} // namespace myumat
#endif // UMAT_MATERIAL_CONFIG_H
