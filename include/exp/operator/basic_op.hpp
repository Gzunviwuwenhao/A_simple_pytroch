#ifndef BASIC_OP_HPP
#define BASIC_OP_HPP

#include "base_config.h"
#include "shape.h"

#include <algorithm>
#include <type_traits>

// 前向声明
namespace opt {
using namespace myutils;
// 基础操作符特性模板
template <typename Tag>
class BasicOpTraits;
// 一元操作符基类
template <typename Tag, typename GradType>
class UnaryOpBase {
  public:
  template <typename Operand>
  static constexpr auto ndim(const Operand &operand) -> decltype(auto) {
    return operand.ndim();
  }

  template <typename Operand>
  static auto size(index_t idx, const Operand &operand) -> decltype(auto) {
    return operand.size(idx);
  }

  template <typename Operand>
  static auto size(const Operand &operand) -> decltype(auto) {
    return operand.size();
  }

  template <typename Operand>
  static auto map(IndexArray &inds, const Operand &operand, data_t scalar) -> data_t {
    return BasicOpTraits<Tag>::unary_map(inds, operand, scalar);
  }
  // 明确包含 Grad 类型
  using Grad = GradType;
};
// 二元操作符基类
template <typename Tag, typename GradLhsType, typename GradRhsType>
class BinaryOpBase {
  public:
  template <typename Lhs, typename Rhs>
  static constexpr auto ndim(const Lhs &lhs, const Rhs &rhs) -> index_t {
    return std::max(lhs.ndim(), rhs.ndim());
  }

  template <typename Lhs, typename Rhs>
  static auto size(index_t idx, const Lhs &lhs, const Rhs &rhs) -> index_t {
    index_t lhs_ndim = lhs.ndim();
    index_t rhs_ndim = rhs.ndim();
    index_t lhs_size = (idx < lhs_ndim) ? lhs.size(lhs_ndim - 1 - idx) : 1;
    index_t rhs_size = (idx < rhs_ndim) ? rhs.size(rhs_ndim - 1 - idx) : 1;

    return std::max(lhs_size, rhs_size);
  }
  template <typename Lhs, typename Rhs>
  static auto size(const Lhs &lhs, const Rhs &rhs) -> mytensor::Shape {
    mytensor::Shape result_shape(ndim(lhs, rhs));
    for (index_t i = 0; i < result_shape.ndim(); ++i) {
      result_shape[i] = size(i, lhs, rhs);
    }
    return result_shape;
  }
  template <typename Lhs, typename Rhs>
  static auto map(IndexArray &inds, const Lhs &lhs, const Rhs &rhs) -> data_t {
    return BasicOpTraits<Tag>::binary_map(inds, lhs, rhs);
  }

  // 明确包含 Grad 类型
  struct Grad {
    using Lhs = GradLhsType;
    using Rhs = GradRhsType;
  };
};
// 梯度基类
template <typename Tag>
class GradBase {
  public:
  using allow_broadcast = typename BasicOpTraits<Tag>::allow_broadcast;

  template <typename GradType, typename OperandType>
  static auto unary_map(IndexArray &inds, const GradType &grad, const OperandType &operand)
      -> data_t {
    return BasicOpTraits<Tag>::unary_grad_map(inds, grad, operand);
  }

  template <typename GradType, typename LhsType, typename RhsType>
  static auto binary_lhs_map(IndexArray &inds, const GradType &grad, const LhsType &lhs,
                             const RhsType &rhs) -> data_t {
    return BasicOpTraits<Tag>::binary_lhs_grad_map(inds, grad, lhs, rhs);
  }

  template <typename GradType, typename LhsType, typename RhsType>
  static auto binary_rhs_map(IndexArray &inds, const GradType &grad, const LhsType &lhs,
                             const RhsType &rhs) -> data_t {
    return BasicOpTraits<Tag>::binary_rhs_grad_map(inds, grad, lhs, rhs);
  }
};
// 操作符标签
struct MinusTag {};
struct AddTag {};
struct MulTag {};
struct SubTag {};
struct ConstantTag {};
// 一元梯度实现
template <typename Tag>
class UnaryGrad : public GradBase<Tag> {
  public:
  using is_lhs = std::false_type;
  using is_rhs = std::false_type;

  template <typename GradType, typename OperandType>
  static auto map(IndexArray &inds, const GradType &grad, const OperandType &operand) -> data_t {
    return GradBase<Tag>::unary_map(inds, grad, operand);
  }
};
// 二元梯度实现
template <typename Tag>
class BinaryGradLhs : public GradBase<Tag> {
  public:
  using is_lhs = std::true_type;
  using is_rhs = std::false_type;

  template <typename GradType, typename LhsType, typename RhsType>
  static auto map(IndexArray &inds, const GradType &grad, const LhsType &lhs, const RhsType &rhs)
      -> data_t {
    return GradBase<Tag>::binary_lhs_map(inds, grad, lhs, rhs);
  }
};

template <typename Tag>
class BinaryGradRhs : public GradBase<Tag> {
  public:
  using is_lhs = std::false_type;
  using is_rhs = std::true_type;

  template <typename GradType, typename LhsType, typename RhsType>
  static auto map(IndexArray &inds, const GradType &grad, const LhsType &lhs, const RhsType &rhs)
      -> data_t {
    return GradBase<Tag>::binary_rhs_map(inds, grad, lhs, rhs);
  }
};
// 一元负号操作符特性
template <>
class BasicOpTraits<MinusTag> {
  public:
  using allow_broadcast = std::true_type;

  template <typename Operand>
  static auto unary_map(IndexArray &inds, const Operand &operand, [[maybe_unused]] data_t scalar)
      -> data_t {
    return -operand.eval(inds);
  }

  template <typename GradType, typename OperandType>
  static auto unary_grad_map(IndexArray &inds, const GradType &grad,
                             [[maybe_unused]] const OperandType &operand) -> data_t {
    return -grad.eval(inds);
  }
};
// 数乘操作符特性
template <>
class BasicOpTraits<ConstantTag> {
  public:
  using allow_broadcast = std::true_type;
  template <typename Operand>
  static auto unary_map(IndexArray &inds, const Operand &operand, data_t scalar) -> data_t {
    return scalar * operand.eval(inds);
  }
  // template <typename GradType, typename OperandType>
  // static auto unary_grad_map(IndexArray &inds, const GradType &grad,
  //                            [[maybe_unused]] const OperandType &operand) -> data_t {
  //   return grad.eval(inds);
  // }
};
// 加法操作符特化
template <>
class BasicOpTraits<AddTag> {
  public:
  using allow_broadcast = std::true_type;

  template <typename Lhs, typename Rhs>
  static auto binary_map(IndexArray &inds, const Lhs &lhs, const Rhs &rhs) -> data_t {
    return lhs.eval(inds) + rhs.eval(inds);
  }

  template <typename GradType, typename LhsType, typename RhsType>
  static auto binary_lhs_grad_map(IndexArray &inds, const GradType &grad,
                                  [[maybe_unused]] const LhsType &lhs,
                                  [[maybe_unused]] const RhsType &rhs) -> data_t {
    return grad.eval(inds);
  }

  template <typename GradType, typename LhsType, typename RhsType>
  static auto binary_rhs_grad_map(IndexArray &inds, const GradType &grad,
                                  [[maybe_unused]] const LhsType &lhs,
                                  [[maybe_unused]] const RhsType &rhs) -> data_t {
    return grad.eval(inds);
  }
};

// 乘法操作符特性
template <>
class BasicOpTraits<MulTag> {
  public:
  using allow_broadcast = std::true_type;

  template <typename Lhs, typename Rhs>
  static auto binary_map(IndexArray &inds, const Lhs &lhs, const Rhs &rhs) -> data_t {
    return lhs.eval(inds) * rhs.eval(inds);
  }

  template <typename GradType, typename LhsType, typename RhsType>
  static auto binary_lhs_grad_map(IndexArray &inds, const GradType &grad,
                                  [[maybe_unused]] const LhsType &lhs, const RhsType &rhs)
      -> data_t {
    return grad.eval(inds) * rhs.eval(inds);
  }

  template <typename GradType, typename LhsType, typename RhsType>
  static auto binary_rhs_grad_map(IndexArray &inds, const GradType &grad, const LhsType &lhs,
                                  [[maybe_unused]] const RhsType &rhs) -> data_t {
    return grad.eval(inds) * lhs.eval(inds);
  }
};

// 减法操作符特性
template <>
class BasicOpTraits<SubTag> {
  public:
  using allow_broadcast = std::true_type;

  template <typename Lhs, typename Rhs>
  static auto binary_map(IndexArray &inds, const Lhs &lhs, const Rhs &rhs) -> data_t {
    return lhs.eval(inds) - rhs.eval(inds);
  }

  template <typename GradType, typename LhsType, typename RhsType>
  static auto binary_lhs_grad_map(IndexArray &inds, const GradType &grad,
                                  [[maybe_unused]] const LhsType &lhs,
                                  [[maybe_unused]] const RhsType &rhs) -> data_t {
    return grad.eval(inds);
  }

  template <typename GradType, typename LhsType, typename RhsType>
  static auto binary_rhs_grad_map(IndexArray &inds, const GradType &grad,
                                  [[maybe_unused]] const LhsType &lhs,
                                  [[maybe_unused]] const RhsType &rhs) -> data_t {
    return -grad.eval(inds);
  }
};

// 具体操作符定义
class Minus : public UnaryOpBase<MinusTag, UnaryGrad<MinusTag>> {};
class Add : public BinaryOpBase<AddTag, BinaryGradLhs<AddTag>, BinaryGradRhs<AddTag>> {};
class Mul : public BinaryOpBase<MulTag, BinaryGradLhs<MulTag>, BinaryGradRhs<MulTag>> {};
class Sub : public BinaryOpBase<SubTag, BinaryGradLhs<SubTag>, BinaryGradRhs<SubTag>> {};
class Constant : public UnaryOpBase<ConstantTag, UnaryGrad<ConstantTag>> {};
} // namespace opt

#endif // BASIC_OP_HPP
