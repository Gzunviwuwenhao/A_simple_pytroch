#ifndef EXP_FUNCTION_H
#define EXP_FUNCTION_H

#include "allocator.h"
#include "exception.h"
#include "exp.hpp"
#include "exp_impl.hpp"
#include "operator/basic_op.hpp"

#include <type_traits>

using namespace myutils;
// 辅助函数用于创建取负表达式
namespace myexp {
// forward declaration
template <typename Opt, typename OI> // Opt 操作符 OI 操作数实现类型
auto _unary_operation_function(const Exp<OI> &operand, data_t scalar)
    -> Exp<UnaryExpImpl<Opt, OI>> {
  return Exp<UnaryExpImpl<Opt, OI>>(
      CacheAlloc::unique_construct<UnaryExpImpl<Opt, OI>>(operand.get_impl_ptr(), scalar));
}
template <typename Opt, typename LI, typename RI>
auto _binary_operation_function(const Exp<LI> &lhs, const Exp<RI> &rhs)
    -> Exp<BinaryExpImpl<Opt, LI, RI>> {
  return Exp<BinaryExpImpl<Opt, LI, RI>>(CacheAlloc::unique_construct<BinaryExpImpl<Opt, LI, RI>>(
      lhs.get_impl_ptr(), rhs.get_impl_ptr()));
}

// 基本运算函数(接口函数)
/**
 * ******************************************************************
 * @brief  basic unary operation function: minus
 * when we want to do some operator likes(-Tensor or minus(Tensor), it will call
 * this function However,  it won't perform the actual computation immediately,
 * instead, it will return a expression tree.
 * @tparam OI
 * @param  operand
 *
 * @return Exp<UnaryExpImpl<opt::Minus, OI>>
 * ******************************************************************
 */
template <typename OI>
inline auto minus(const Exp<OI> &operand) -> Exp<UnaryExpImpl<opt::Minus, OI>> {
  return _unary_operation_function<opt::Minus, OI>(operand, 1);
}
// 数乘
template <typename OI>
inline auto Constant(const Exp<OI> &operand, data_t scalar)
    -> Exp<UnaryExpImpl<opt::Constant, OI>> {
  return _unary_operation_function<opt::Constant, OI>(operand, scalar);
}
// 加法
template <typename LI, typename RI>
inline auto add(const Exp<LI> &lhs, const Exp<RI> &rhs) -> Exp<BinaryExpImpl<opt::Add, LI, RI>> {
  if (std::is_same_v<opt::BasicOpTraits<opt::AddTag>::allow_broadcast, std::true_type>) {
    CHECK_EXP_BROADCAST(lhs.impl(), rhs.impl(), "Broadcast verification failed");
  } else {
    CHECK_EXP_SAME_SHAPE(lhs.impl(), rhs.impl(), "Shape verification failed");
  }

  return _binary_operation_function<opt::Add, LI, RI>(lhs, rhs);
}
// 乘法
template <typename LI, typename RI>
inline auto Mul(const Exp<LI> &lhs, const Exp<RI> &rhs) -> Exp<BinaryExpImpl<opt::Mul, LI, RI>> {
  if (std::is_same_v<opt::BasicOpTraits<opt::MulTag>::allow_broadcast, std::true_type>) {
    CHECK_EXP_BROADCAST(lhs.impl(), rhs.impl(), "Broadcast verification failed");
  } else {
    CHECK_EXP_SAME_SHAPE(lhs.impl(), rhs.impl(), "Shape verification failed");
  }
  return _binary_operation_function<opt::Mul, LI, RI>(lhs, rhs);
}
// 减法
template <typename LI, typename RI>
inline auto Sub(const Exp<LI> &lhs, const Exp<RI> &rhs) -> Exp<BinaryExpImpl<opt::Sub, LI, RI>> {
  if (std::is_same_v<opt::BasicOpTraits<opt::SubTag>::allow_broadcast, std::true_type>) {
    CHECK_EXP_BROADCAST(lhs.impl(), rhs.impl(), "Broadcast verification failed");
  } else {
    CHECK_EXP_SAME_SHAPE(lhs.impl(), rhs.impl(), "Shape verification failed");
  }
  return _binary_operation_function<opt::Sub, LI, RI>(lhs, rhs);
}
// 张量的迹
// template <typename OI>
// inline auto trace(const Exp<OI>) -> Exp<UnaryExpImpl<opt::trace, OI>> {}
// 符号重载的调用

template <typename OI>
inline auto operator-(const Exp<OI> &operand) -> Exp<UnaryExpImpl<opt::Minus, OI>> {
  return minus<OI>(operand);
}
template <typename OI>
inline auto operator*(data_t lhs, const Exp<OI> &rhs) -> Exp<UnaryExpImpl<opt::Constant, OI>> {
  return Constant<OI>(rhs, lhs);
}
template <typename OI>
inline auto operator*(const Exp<OI> &lhs, data_t rhs) -> Exp<UnaryExpImpl<opt::Constant, OI>> {
  return Constant<OI>(lhs, rhs);
}
template <typename LI, typename RI>
inline auto operator*(const Exp<LI> &lhs, const Exp<RI> &rhs)
    -> Exp<BinaryExpImpl<opt::Mul, LI, RI>> {
  return Mul<LI, RI>(lhs, rhs);
}

template <typename LI, typename RI>
inline auto operator+(const Exp<LI> &lhs, const Exp<RI> &rhs)
    -> Exp<BinaryExpImpl<opt::Add, LI, RI>> {
  return add<LI, RI>(lhs, rhs);
}

template <typename LI, typename RI>
inline auto operator-(const Exp<LI> &lhs, const Exp<RI> &rhs)
    -> Exp<BinaryExpImpl<opt::Sub, LI, RI>> {
  return Sub<LI, RI>(lhs, rhs);
}

} // namespace myexp

#endif // EXP_FUNCTION_H
