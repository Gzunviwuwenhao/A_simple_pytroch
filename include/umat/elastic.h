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
#include "tensor/tensor.h"
namespace myumat {
using namespace mytensor;
auto get_stiffness_matrix(const Tensor &stress) -> Tensor;
} // namespace myumat
#endif // UMAT_ELASTIC_H