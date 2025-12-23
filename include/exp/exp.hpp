#ifndef EXP_EXP_HPP
#define EXP_EXP_HPP

#include "allocator.h"
#include "exp_impl.hpp"
#include "exp_impl_ptr.hpp"
#include "operator/basic_op.hpp"
namespace myexp {
// forward declaration
template <typename ImplType>
class ExpImplPtr;

template <typename ImplType>
class Exp {
  public:
  Exp() : impl_ptr() {};
  explicit Exp(CacheAlloc::NonUniquePtr<ImplType> &&impl_ptr) : impl_ptr(std::move(impl_ptr)) {}
  //
  auto get_impl_ptr() const -> const ExpImplPtr<ImplType> & { return impl_ptr; }
  //
  auto impl() const -> const ImplType & { return *impl_ptr; }

  protected: // 成员
  ExpImplPtr<ImplType> impl_ptr;
}; // class Exp
// forward declaration
template <typename OI>
auto operator-(const Exp<OI> &operand) -> Exp<UnaryExpImpl<opt::Minus, OI>>;

template <typename LI, typename RI>
auto operator-(const Exp<LI> &lhs, const Exp<RI> &rhs) -> Exp<BinaryExpImpl<opt::Sub, LI, RI>>;

template <typename LI, typename RI>
auto operator+(const Exp<LI> &lhs, const Exp<RI> &rhs) -> Exp<BinaryExpImpl<opt::Add, LI, RI>>;

template <typename LI, typename RI>
auto operator*(const Exp<LI> &lhs, const Exp<RI> &rhs) -> Exp<BinaryExpImpl<opt::Mul, LI, RI>>;

template <typename OI>
auto operator*(data_t lhs, const Exp<OI> &rhs) -> Exp<UnaryExpImpl<opt::Constant, OI>>;
template <typename OI>
auto operator*(const Exp<OI> &lhs, data_t rhs) -> Exp<UnaryExpImpl<opt::Constant, OI>>;
} // namespace myexp

#endif // EXP_EXP_HPP
