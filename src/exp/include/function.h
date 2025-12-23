#ifndef EXP_FUNCTION_H
#define EXP_FUNCTION_H

#include "allocator.h"
#include "exception.h"
#include "exp.hpp"
#include "exp_impl.hpp"
#include "operator/basic_op.hpp"
#include "operator/einsum.h"
#include "operator/matrix_op.hpp"
#include "operator/tensor_dot.hpp"

// #include "operator/tensor_dot.hpp"
#include <string>
#include <type_traits>

// 辅助函数用于创建取负表达式
namespace myexp {
using namespace myutils;
// forward declaration
template <typename Opt, typename OI,
          typename... Args> // Opt 操作符 OI 操作数实现类型
auto _unary_operation_function(const Exp<OI> &operand, Args &&...args)
    -> Exp<UnaryExpImpl<Opt, OI, std::decay_t<Args>...>> {
  return Exp<UnaryExpImpl<Opt, OI, std::decay_t<Args>...>>(
      CacheAlloc::unique_construct<UnaryExpImpl<Opt, OI, std::decay_t<Args>...>>(
          operand.get_impl_ptr(), std::forward<Args>(args)...));
}
template <typename Opt, typename LI, typename RI, typename... Args>
auto _binary_operation_function(const Exp<LI> &lhs, const Exp<RI> &rhs, Args &&...args)
    -> Exp<BinaryExpImpl<Opt, LI, RI, std::decay_t<Args>...>> {
  return Exp<BinaryExpImpl<Opt, LI, RI, std::decay_t<Args>...>>(
      CacheAlloc::unique_construct<BinaryExpImpl<Opt, LI, RI, std::decay_t<Args>...>>(
          lhs.get_impl_ptr(), rhs.get_impl_ptr(), std::forward<Args>(args)...));
}
template <typename Opt, typename ExpList, typename... Args>
auto _poly_operation_function(const Exp<ExpList> &list, Args &&...args)
    -> Exp<PolyExpImpl<Opt, ExpList>> {
  return Exp<PolyExpImpl<Opt, ExpList>>(CacheAlloc::unique_construct<PolyExpImpl<Opt, ExpList>>(
      list.get_impl_ptr(), std::forward<Args>(args)...));
}
// 基本运算函数(接口函数)
/**
 * ******************************************************************
 * @brief  basic unary operation function: minus
 * when we want to do some operator likes(-Tensor or minus(Tensor), it
 * will call this function However,  it won't perform the actual
 * computation immediately, instead, it will return a expression tree.
 * @tparam OI
 * @param  operand
 *
 * @return Exp<UnaryExpImpl<opt::Minus, OI>>
 * ******************************************************************
 */

// // 单张量的缩并
// template <typename OI>
// inline auto contract(const Exp<OI> &operand, IndexArray dims)
//     -> Exp<UnaryExpImpl<opt::UnaryContract, OI, IndexArray>> {
//   return _unary_operation_function<opt::UnaryContract, OI, IndexArray>(operand, std::move(dims));
// }
template <typename TensorList>
inline auto einsum(std::string equation, const ExpList<TensorList> &list)
    -> Exp<PolyExpImpl<opt::einsum_impl, TensorList>> {
  return _poly_operation_function<opt::einsum_impl, TensorList>(list, equation);
}
// 符号重载的调用
template <typename OI>
inline auto operator-(const Exp<OI> &operand) -> Exp<UnaryExpImpl<opt::Minus, OI>> {
  _unary_operation_function<opt::Minus, OI>(operand);
}
template <typename OI>
inline auto operator*(data_t lhs, const Exp<OI> &rhs)
    -> Exp<UnaryExpImpl<opt::Constant, OI, data_t>> {
  return _unary_operation_function<opt::Constant, OI>(rhs, std::move(lhs));
}
template <typename OI>
inline auto operator*(const Exp<OI> &lhs, data_t rhs)
    -> Exp<UnaryExpImpl<opt::Constant, OI, data_t>> {
  return _unary_operation_function<opt::Constant, OI>(lhs, std::move(rhs));
}
template <typename LI, typename RI>
inline auto operator*(const Exp<LI> &lhs, const Exp<RI> &rhs)
    -> Exp<BinaryExpImpl<opt::Mul, LI, RI>> {
  return _binary_operation_function<opt::Mul, LI, RI>(lhs, rhs);
}

template <typename LI, typename RI>
inline auto operator+(const Exp<LI> &lhs, const Exp<RI> &rhs)
    -> Exp<BinaryExpImpl<opt::Add, LI, RI>> {
  return _binary_operation_function<opt::Add, LI, RI>(lhs, rhs);
}

template <typename LI, typename RI>
inline auto operator-(const Exp<LI> &lhs, const Exp<RI> &rhs)
    -> Exp<BinaryExpImpl<opt::Sub, LI, RI>> {
  return _binary_operation_function<opt::Sub, LI, RI>(lhs, rhs);
}

} // namespace myexp

#endif // EXP_FUNCTION_H
