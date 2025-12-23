/*********************************************************************
 * @file umat_impl.h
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
#ifndef UMAT_UMAT_IMPL_H
#define UMAT_UMAT_IMPL_H
#include "tensor.h"

namespace myumat {
using namespace mytensor;
using data_t = myutils::data_t;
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
               DataArray &statev);
/*********************************************************************
 * @brief: This function is used to convert a stress array into a 3×3
 *         second-order tensor.
 * @param  data: The array pointer is provided by the finite element
 * @param  size: Size of the array
 *
 * @return Tensor: A 3×3 second-order stress tensor
 * @version 1.0.1
 * @date 2025-11-17
 *********************************************************************/
auto convert_stress_to_tensor(data_t *data, int size) -> Tensor;
/*********************************************************************
 * @brief: This function is used to convert a strain array into a 3×3
 *         second-order tensor.
 * @param  data: The array pointer is provided by the finite element
 * @param  size: Size of the array
 *
 * @return Tensor: A 3×3 second-order strain tensor
 * @version 1.0.1
 * @date 2025-11-17
 *********************************************************************/
auto convert_strain_to_tensor(data_t *data, int size) -> Tensor;
} // namespace myumat

#endif // UMAT_UMAT_IMPL_H