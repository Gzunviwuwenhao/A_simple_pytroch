#ifndef BASIC_OP_HPP
#define BASIC_OP_HPP

#include "array.hpp"
#include "base_config.h"
#include "exception.h"
#include "exp_impl.hpp"
#include "shape.h"
#include <type_traits>

namespace myexp {

namespace opt {
// 使用命名空间
using namespace myutils;
using myexp::EmptyState;
using myexp::StateTraits;
// forward declaration
template <typename Tag>
class BasicOpTraits;
// 操作符标签
struct MinusTag {};
struct ConstantTag {};
struct AddTag {};
struct MulTag {};
struct SubTag {};
// 一元操作符基类
template <typename Tag, typename GradType>
class UnaryOpBase {
  public:
  using StateType = typename BasicOpTraits<Tag>::StateType;
  using allow_broadcast = typename BasicOpTraits<Tag>::allow_broadcast;
  template <typename Operand, typename State>
  static auto ndim(const Operand &operand, const State & /*state*/) -> index_t {
    return operand.ndim();
  }
  template <typename Operand, typename State>
  static auto size(index_t idx, const Operand &operand, const State & /*state*/) -> index_t {
    return operand.size(idx);
  }
  template <typename Operand, typename State>
  static auto map(IndexArray &inds, const Operand &operand, const State &state) -> data_t {
    return BasicOpTraits<Tag>::unary_map(inds, operand, state);
  }
  // 明确包含 Grad 类型
  using Grad = GradType;
};
// 二元操作符基类
template <typename Tag, typename GradLhsType, typename GradRhsType>
class BinaryOpBase {
  public:
  template <typename Lhs, typename Rhs>
  static auto ndim(const Lhs &lhs, const Rhs &rhs) -> index_t {
    return std::max(lhs.ndim(), rhs.ndim());
  }
  template <typename Lhs, typename Rhs>
  static auto size(index_t idx, const Lhs &lhs, const Rhs &rhs) -> index_t {
    return std::max(lhs.size(idx), rhs.size(idx));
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
// =================================一元负号操作符特性=======================================
template <>
class BasicOpTraits<MinusTag> {
  public:
  // 允许广播
  using allow_broadcast = std::true_type;
  // 声明无状态
  using StateType = EmptyState;
  //
  template <typename Operand, typename... Args>
  static auto create_state(const Operand & /*operand*/, Args &&.../*args*/) -> StateType {
    return EmptyState{};
  }
  template <typename Operand, typename State>
  static auto ndim(const Operand &operand, const State & /*state*/) -> index_t {
    return operand.ndim();
  }
  template <typename Operand, typename State>
  static auto size(index_t idx, const Operand &operand, const State & /*state*/) -> index_t {
    return operand.size(idx);
  }
  template <typename Operand, typename State = EmptyState>
  static auto map(IndexArray &inds, const Operand &operand, const State & /*state*/) -> data_t {
    return -operand.eval(inds);
  }

  template <typename Grad, typename Operand, typename State = EmptyState>
  static auto map_grad(IndexArray &inds, const Grad &grad, const Operand & /*operand*/,
                       const State & /*state*/) -> data_t {
    return -grad.eval(inds);
  }
};
// 数乘操作符特性
template <>
class BasicOpTraits<ConstantTag> {
  public:
  // 允许广播
  using allow_broadcast = std::true_type;
  // 声明无状态
  struct StateType {
    data_t scalar_; // 数乘的标量因子
  };
  //
  template <typename Operand>
  static auto create_state(const Operand & /*operand*/, data_t scalar) -> StateType {
    return {.scalar_ = scalar};
  }
  template <typename Operand, typename State>
  static auto ndim(const Operand &operand, const State & /*state*/) -> index_t {
    return operand.ndim();
  }
  template <typename Operand, typename State>
  static auto size(index_t idx, const Operand &operand, const State & /*state*/) -> index_t {
    return operand.size(idx);
  }
  template <typename Operand, typename State>
  static auto map(IndexArray &inds, const Operand &operand, const State &state) -> data_t {
    return state.scalar_ * operand.eval(inds);
  }

  template <typename Grad, typename Operand, typename State>
  static auto map_grad(IndexArray &inds, const Grad &grad, const Operand & /*operand*/,
                       const State &state) -> data_t {
    return state.scalar_ * grad.eval(inds);
  }
};
// 加法操作符特化
template <>
class BasicOpTraits<AddTag> {
  public:
  using allow_broadcast = std::true_type;
  struct StateType {
    mytensor::Shape shape_; // 数乘的标量因子
  };

  template <typename Lhs, typename Rhs>
  static auto create_state(const Lhs &lhs, const Rhs &rhs) -> StateType {
    CHECK_EXP_BROADCAST(lhs, rhs, "Broadcast verification failed");
    index_t op_ndim = std::max(lhs.ndim(), rhs.ndim());
    mytensor::Shape res_shape(op_ndim);
    for (index_t i = 0; i < op_ndim; ++i) {
      res_shape[i] = std::max(lhs.size(i), rhs.size(i));
    }
    return {.shape_ = res_shape};
  }
  template <typename Lhs, typename Rhs, typename State>
  static auto ndim(const Lhs & /*lhs*/, const Rhs & /*rhs*/, const State &state) -> index_t {
    return state.shape_.size();
  }

  template <typename Lhs, typename Rhs, typename State>
  static auto size(index_t idx, const Lhs & /*lhs*/, const Rhs & /*rhs*/, const State &state)
      -> index_t {
    return state.shape_.size(idx);
  }

  template <typename Lhs, typename Rhs, typename State>
  static auto map(IndexArray &inds, const Lhs &lhs, const Rhs &rhs, const State & /*state*/)
      -> data_t {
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
  struct StateType {
    mytensor::Shape shape_; // 数乘的标量因子
  };

  template <typename Lhs, typename Rhs>
  static auto create_state(const Lhs &lhs, const Rhs &rhs) -> StateType {
    CHECK_EXP_BROADCAST(lhs, rhs, "Broadcast verification failed");
    index_t op_ndim = std::max(lhs.ndim(), rhs.ndim());
    mytensor::Shape res_shape(op_ndim);
    for (index_t i = 0; i < op_ndim; ++i) {
      res_shape[i] = std::max(lhs.size(i), rhs.size(i));
    }
    return {.shape_ = res_shape};
  }
  template <typename Lhs, typename Rhs, typename State>
  static auto ndim(const Lhs & /*lhs*/, const Rhs & /*rhs*/, const State &state) -> index_t {
    return state.shape_.size();
  }

  template <typename Lhs, typename Rhs, typename State>
  static auto size(index_t idx, const Lhs & /*lhs*/, const Rhs & /*rhs*/, const State &state)
      -> index_t {
    return state.shape_.size(idx);
  }

  template <typename Lhs, typename Rhs, typename State>
  static auto map(IndexArray &inds, const Lhs &lhs, const Rhs &rhs, const State & /*state*/)
      -> data_t {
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
  struct StateType {
    mytensor::Shape shape_; // 数乘的标量因子
  };

  template <typename Lhs, typename Rhs>
  static auto create_state(const Lhs &lhs, const Rhs &rhs) -> StateType {
    CHECK_EXP_BROADCAST(lhs, rhs, "Broadcast verification failed");
    index_t op_ndim = std::max(lhs.ndim(), rhs.ndim());
    mytensor::Shape res_shape(op_ndim);
    for (index_t i = 0; i < op_ndim; ++i) {
      res_shape[i] = std::max(lhs.size(i), rhs.size(i));
    }
    return {.shape_ = res_shape};
  }
  template <typename Lhs, typename Rhs, typename State>
  static auto ndim(const Lhs & /*lhs*/, const Rhs & /*rhs*/, const State &state) -> index_t {
    return state.shape_.size();
  }

  template <typename Lhs, typename Rhs, typename State>
  static auto size(index_t idx, const Lhs & /*lhs*/, const Rhs & /*rhs*/, const State &state)
      -> index_t {
    return state.shape_.size(idx);
  }

  template <typename Lhs, typename Rhs, typename State>
  static auto map(IndexArray &inds, const Lhs &lhs, const Rhs &rhs, const State & /*state*/)
      -> data_t {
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
class Minus : public BasicOpTraits<MinusTag> {};
class Constant : public BasicOpTraits<ConstantTag> {};
class Add : public BasicOpTraits<AddTag> {};
class Mul : public BasicOpTraits<MulTag> {};
class Sub : public BasicOpTraits<SubTag> {};

} // namespace opt
} // namespace myexp
#endif // BASIC_OP_HPP
