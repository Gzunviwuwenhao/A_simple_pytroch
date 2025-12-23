/*********************************************************************
 * @file umat_impl.cpp
 * @brief
 * @author wwh (617082766@qq.com)
 * @version 1.0.1
 * @date 2025-11-17
 * @copyright Copyright (c) 2025  wuwenhao 617082766@qq.com
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License version
 * 3 as published by the Free Software Foundation.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <http://www.gnu.org/licenses/>
 * -------------------------------------------------------------------
 * Remark
 * -------------------------------------------------------------------
 * Change History :
 * <Date>        |<Version> |<Author>  |Description
 * 2025-11-17    |1.0.1     |Wuwenhao  |Create file
 *********************************************************************/
#include "umat_impl.h"
#include "array.hpp"
#include "elastic.h"
#include "function.h"
#include "material_config.h"
#include "shape.h"
#include "tensor.h"

namespace myumat {
/*********************************************************************
 * @brief
 * @param  stress : A 3×3 second-order stress   tensor
 * @param  strain : A 3×3 second-order strain   tensor
 * @param  dstrain: A 3×3 second-order dstrain  tensor
 * @param  drot   : A 3x3 second-order rotation tensor
 * @param  statev : A state variable array of size NSTATV to be
 * updated by the UMAT,which includes following variables:
 * void_ratio = statev(0) : current void ratio
 * harden     = statev(1) : current hardening parameter
 * Fabric_[0] = statev(2) : fabric evlution F11
 * Fabric_[1] = statev(3) : fabric evlution F22
 * Fabric_[2] = statev(4) : fabric evlution F33
 * Fabric_[3] = statev(5) : fabric evlution F12,F21
 * Fabric_[4] = statev(6) : fabric evlution F13,F31
 * Fabric_[5] = statev(7) : fabric evlution F23,F32
 * @version 1.0.1
 * @date 2025-11-17
 *********************************************************************/
void umat_impl(Tensor &stress, const Tensor &strain,
               const Tensor &dstrain, const Tensor &drot,
               DataArray &statev) {
  // get the state varaiable
  data_t void_ratio = statev[0];
  data_t harden = statev[1];
  data_t Fabric_[9] = {statev[2], statev[5], statev[6],
                       statev[5], statev[3], statev[7],
                       statev[6], statev[7], statev[4]};
  Tensor fabric(static_cast<data_t *>(Fabric_), {3, 3});
  data_t pressure_ini = stress.trace() / 3.0;
  if (pressure_ini < tenso) {

  } else {
    auto dsigde = get_stiffness_matrix(stress, void_ratio);
  }
}
/*********************************************************************
 * @brief: This function is used to convert a stress array
 * into a 3×3 second-order tensor.
 * @param  data: The array pointer is provided by the finite element
 * @param  size: Size of the array
 *
 * @return Tensor: A 3×3 second-order stress tensor
 * @version 1.0.1
 * @date 2025-11-17
 *********************************************************************/
auto convert_stress_to_tensor(data_t *data, int size) -> Tensor {
  Shape shape = {3, 3};

  if (size == 3) {
    data_t temp0[9] = {-data[0], -data[2], 0.0f, -data[2], -data[1],
                       0.0f,     0.0f,     0.0f, 0.0f};
    return {static_cast<data_t *>(temp0), shape};
  } else if (size == 4) {
    data_t temp1[9] = {-data[0], -data[3], 0.0f, -data[3], -data[1],
                       0.0f,     0.0f,     0.0f, -data[2]};
    return {static_cast<data_t *>(temp1), shape};
  } else {
    data_t temp2[9] = {-data[0], -data[3], -data[4],
                       -data[3], -data[1], -data[5],
                       -data[4], -data[5], -data[2]};
    return {static_cast<data_t *>(temp2), shape};
  }
}
/*********************************************************************
 * @brief: This function is used to convert a strain array into
 *         a 3×3 second-order tensor.
 * @param  data: The array pointer is provided by the finite element
 * @param  size: Size of the array
 *
 * @return Tensor: A 3×3 second-order strain tensor
 * @version 1.0.1
 * @date 2025-11-17
 *********************************************************************/
auto convert_strain_to_tensor(data_t *data, int size) -> Tensor {
  Shape shape = {3, 3};
  double two = 2.0f;
  if (size == 3) {
    data_t temp0[9] = {-data[0], -data[2] / two,
                       0.f,      -data[2] / two,
                       -data[1], 0.f,
                       0.f,      0.f,
                       0.f};
    return {static_cast<data_t *>(temp0), shape};
  } else if (size == 4) {
    data_t temp1[9] = {-data[0], -data[3] / two,
                       0.f,      -data[3] / two,
                       -data[1], 0.f,
                       0.f,      0.f,
                       -data[2]};
    return {static_cast<data_t *>(temp1), shape};
  } else {
    data_t temp2[9] = {-data[0],       -data[3] / two, -data[4] / two,
                       -data[3] / two, -data[1],       -data[5] / two,
                       -data[4] / two, -data[5] / two, -data[2]};
    return {static_cast<data_t *>(temp2), shape};
  }
}

} // namespace myumat
