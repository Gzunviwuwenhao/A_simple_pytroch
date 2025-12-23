/*********************************************************************
 * @file umat.cpp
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
#include "array.hpp"
#include "tensor.h"
#include "umat_impl.h"
#include <SMABase/PublicInterfaces/omi_for_c.h>

namespace myumat {
using namespace mytensor;
using namespace myutils;

extern "C" void FOR_NAME(umat, UMAT)(
    double *stress, double *statev, double *ddsdde, double *sse,
    double *spd, double *scd, double *rpl, double *ddsddt,
    double *drplde, double *drpldt, double *strain, double *dstrain,
    double *time, double *dtime, double *temp, double *dtemp,
    double *predef, double *dpred, char *cmname, int *ndi, int *nshr,
    int *ntens, int *nstatv, double *props, int *nprops,
    double *coords, double *drot, double *pnewdt, double *celent,
    double *dfgrd0, double *dfgrd1, int *noel, int *npt, int *layer,
    int *kspt, int *jstep, int *kinc) {
  //
  Tensor stress_ = convert_stress_to_tensor(stress, *ntens);
  Tensor strain_ = convert_strain_to_tensor(strain, *ntens);
  Tensor dstrain_ = convert_strain_to_tensor(dstrain, *ntens);
  Tensor drot_(drot, {3, 3});
  DataArray statev_(statev, *nstatv);
  DataArray props_(props, *nprops);
  umat_impl(stress_, strain_, dstrain_, drot_, statev_);
}

} // namespace myumat