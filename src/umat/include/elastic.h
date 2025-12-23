/*********************************************************************
 * @file elastic.h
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
#ifndef UMAT_ELASTIC_H
#define UMAT_ELASTIC_H
#include "function.h"
#include "material_config.h"
#include "tensor.h"
#include "test_config.h"
#include <cmath>

namespace myumat {
using namespace mytensor;
/*********************************************************************
 * @brief Get the stiffness matrix object
 * @param  stress
 * @param  voidr
 *
 * @return decltype(auto)
 * @version 1.0.1
 * @date 2025-11-18
 *********************************************************************/
inline auto get_stiffness_matrix(const Tensor &stress, data_t void_ratio) -> decltype(auto) {
  Tensor P_exp = myexp::contract(stress, IndexArray{0, 1});
  data_t P = P_exp.item() / 3.0;
  data_t G = fmax(G0 * pow((2.973 - void_ratio), 2.0) / (1.0 + void_ratio) * sqrt(Pa * P), epsilon);
  data_t Kela = 2.0 * G * (1.0 + nu) / 3.0 / (1.0 - 2.0 * nu);
  Tensor veiw1 = delta.view({3, 3, 1, 1});
  Tensor veiw2 = delta.view({1, 1, 3, 3});
  Tensor veiw3 = delta.view({3, 1, 3, 1});
  Tensor veiw4 = delta.view({1, 3, 1, 3});
  Tensor veiw5 = delta.view({3, 1, 1, 3});
  Tensor veiw6 = delta.view({1, 3, 3, 1});
  return (Kela - 2.0 / 3.0 * G) * veiw1 * veiw2 + G * (veiw3 * veiw4 + veiw5 * veiw6);
}
} // namespace myumat
#endif // UMAT_ELASTIC_H
