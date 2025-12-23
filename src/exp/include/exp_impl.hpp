#ifndef EXP_IMPL_HPP
#define EXP_IMPL_HPP
#include "allocator.h"
#include "array.hpp"
#include "base_config.h"
#include "shape.h"
// standard lib
#include <atomic>
#include <cstddef>
#include <mutex>
#include <tuple>
#include <type_traits>
#include <utility> // for std::index_sequence, std::make_index_sequence
namespace myexp {

// forward declaration
template <typename ImplType>
class ExpImpl;
template <typename ImplType> // ImplType = Tensorimpl
class ExpImplPtr;
template <typename ImplType>
using OperandImplPtr = ExpImplPtr<ImplType>;
template <typename Opt, typename OIType, typename... Args>
class UnaryExpImpl;
template <typename Opt, typename LI, typename RI, typename... Args>
class BinaryExpImpl;

//
using namespace myutils;

// C++14 compatible apply implementation
namespace detail {
template <typename F, typename Tuple, std::size_t... I>
auto apply_impl(F &&f, Tuple &&t, std::index_sequence<I...>) -> decltype(auto) {
  return std::forward<F>(f)(std::get<I>(std::forward<Tuple>(t))...);
}
} // namespace detail

template <typename F, typename Tuple>
auto apply(F &&f, Tuple &&t) -> decltype(auto) {
  return detail::apply_impl(
      std::forward<F>(f), std::forward<Tuple>(t),
      std::make_index_sequence<std::tuple_size<typename std::decay<Tuple>::type>::value>{});
}

// Expression implementation base class
template <typename ImplType>
class ExpImpl {
  friend class ExpImplPtr<ImplType>;

  public:
  // default constructor
  ExpImpl() = default;
  // copy constructor
  ExpImpl(const ExpImpl<ImplType> &other) : deleter_(other.deleter_) {
    ref_count_.store(other.ref_count_.load(std::memory_order_relaxed), std::memory_order_relaxed);
    std::lock_guard<std::mutex> lock(other.mtx_);
  }
  // move constructor
  ExpImpl(ExpImpl<ImplType> &&other) noexcept : deleter_(std::move(other.deleter_)) {
    ref_count_.store(other.ref_count_.load(std::memory_order_relaxed), std::memory_order_relaxed);
    std::lock_guard<std::mutex> lock(other.mtx_);
  }
  // operator overloading
  auto operator=(const ExpImpl &other) -> ExpImpl & {
    if (this != &other) {
      std::lock(mtx_, other.mtx_);
      std::lock_guard<std::mutex> lock1(mtx_, std::adopt_lock);
      std::lock_guard<std::mutex> lock2(other.mtx_, std::adopt_lock);

      ref_count_.store(other.ref_count_.load(std::memory_order_relaxed), std::memory_order_relaxed);
      deleter_ = other.deleter_;
    }
    return *this;
  }
  // move assignment operator
  auto operator=(ExpImpl &&other) noexcept -> ExpImpl & {
    if (this != &other) {
      std::lock(mtx_, other.mtx_);
      std::lock_guard<std::mutex> lock1(mtx_, std::adopt_lock);
      std::lock_guard<std::mutex> lock2(other.mtx_, std::adopt_lock);

      ref_count_.store(other.ref_count_.load(std::memory_order_relaxed), std::memory_order_relaxed);
      deleter_ = std::move(other.deleter_);
    }
    return *this;
  }
  // increment reference count
  void inc_ref_count() { ref_count_.fetch_add(1, std::memory_order_relaxed); }
  // decrement reference count
  void dec_ref_count() {
    if (ref_count_.fetch_sub(1, std::memory_order_acq_rel) == 1) {
      deleter_(static_cast<ImplType *>(this));
    }
  }
  // get current reference count
  auto ref_count() const -> index_t { return ref_count_.load(std::memory_order_relaxed); }

  protected:
  ~ExpImpl() = default;

  private:
  mutable std::mutex mtx_;
  std::atomic<index_t> ref_count_{0};
  CacheAlloc::NonTrivial_Delete_Handler<ImplType> deleter_; // 自定义删除器
};
// State traits system for operator state management
struct EmptyState {}; // Zero-overhead state for stateless operators

// Default state traits - returns EmptyState for stateless operators
template <typename Opt>
struct StateTraits {
  public:
  using StateType = typename Opt::StateType;

  template <typename OI, typename... Args>
  static auto create_state(const OI & /*operand*/, Args &&.../*args*/) -> StateType {
    return StateType{};
  }
  template <typename LI, typename RI, typename... Args>
  static auto create_state(const LI & /*lhs*/, const RI & /*rhs*/, Args &&.../*args*/)
      -> StateType {
    return StateType{};
  }
};
/*********************************************************************
 * @brief
 * @tparam Opt
 * @tparam OI
 * @tparam Args
 *
 * @version 1.0.2
 * @date 2025-11-23
 *********************************************************************/
template <typename Opt, typename OI, typename... Args>
class UnaryExpImpl : public ExpImpl<UnaryExpImpl<Opt, OI, Args...>> {
  public:
  explicit UnaryExpImpl(const ExpImplPtr<OI> &ptr, Args &&...args)
      : operand_ptr(ptr), state_(Opt::create_state(*operand_ptr, std::forward<Args>(args)...)) {}

  // CRTP funcitons inline definitions
  [[nodiscard]] auto ndim() const -> index_t { return Opt::ndim(*operand_ptr, state_); }
  [[nodiscard]] auto size(index_t idx) const -> index_t {
    return Opt::size(idx, *operand_ptr, state_);
  }

  [[nodiscard]] auto size() const -> mytensor::Shape {
    if (this->ndim() == 0) {
      return {1}; // 兼容标量
    }
    mytensor::Shape shape(ndim());
    for (index_t i = 0; i < ndim(); ++i) {
      shape[i] = size(i);
    }
    return shape;
  }

  [[nodiscard]] auto eval(IndexArray &inds) const -> data_t {
    return Opt::map(inds, *operand_ptr, state_);
  }
  [[nodiscard]] auto eval(index_t idx) const -> data_t {
    return Opt::map(idx, *operand_ptr, state_);
  }
  [[nodiscard]] auto requires_grad() const -> bool {
    return Opt::requires_grad(*operand_ptr, state_);
  }

  private:
  ExpImplPtr<OI> operand_ptr;
  typename StateTraits<Opt>::StateType state_;
};
/*********************************************************************
 * @brief
 * @tparam Opt
 * @tparam LI
 * @tparam RI
 *
 * @version 1.0.1
 * @date 2025-11-19
 *********************************************************************/
template <typename Opt, typename LI, typename RI, typename... Args>
class BinaryExpImpl : public ExpImpl<BinaryExpImpl<Opt, LI, RI, Args...>> {
  public:
  BinaryExpImpl(const ExpImplPtr<LI> &lhs_ptr, const ExpImplPtr<RI> &rhs_ptr, Args &&...args)
      : lhs_ptr_(lhs_ptr), rhs_ptr_(rhs_ptr),
        state_(Opt::create_state(*lhs_ptr, *rhs_ptr, std::forward<Args>(args)...)) {}
  //
  [[nodiscard]] auto ndim() const -> index_t { return Opt::ndim(*lhs_ptr_, *rhs_ptr_, state_); }
  [[nodiscard]] auto size(index_t idx) const -> index_t {
    return Opt::size(idx, *lhs_ptr_, *rhs_ptr_, state_);
  }
  [[nodiscard]] auto size() const -> mytensor::Shape {
    if (ndim() == 0)
      return {1};
    mytensor::Shape shape(ndim());
    for (index_t i = 0; i < ndim(); ++i) {
      shape[i] = size(i);
    }
    return shape;
  }
  [[nodiscard]] auto eval(IndexArray &inds) const -> data_t {
    return Opt::map(inds, *lhs_ptr_, *rhs_ptr_, state_);
  }
  [[nodiscard]] auto requires_grad() const -> bool {
    return lhs_ptr_->requires_grad() || rhs_ptr_->requires_grad();
  }

  private:
  ExpImplPtr<LI> lhs_ptr_;
  ExpImplPtr<RI> rhs_ptr_;
  typename StateTraits<Opt>::StateType state_;
};
template <typename Opt, typename ExpList, typename... Args>
class PolyExpImpl : public ExpImpl<PolyExpImpl<Opt, ExpList, Args...>> {
  PolyExpImpl(const ExpImplPtr<ExpList> list, Args &&...args)
      : poly_ptr(list), state_(Opt::create_state(*poly_ptr, std::forward<Args>(args)...)) {}
  //
  [[nodiscard]] auto ndim() const -> index_t { return Opt::ndim(*poly_ptr, state_); }
  [[nodiscard]] auto size(index_t idx) const -> index_t {
    return Opt::size(idx, *poly_ptr, state_);
  }
  [[nodiscard]] auto size() const -> mytensor::Shape {
    if (ndim() == 0)
      return {1};
    mytensor::Shape shape(ndim());
    for (index_t i = 0; i < ndim(); ++i) {
      shape[i] = size(i);
    }
    return shape;
  }
  ExpImplPtr<ExpList> poly_ptr;
  typename StateTraits<Opt>::StateType state_;
};
} // namespace myexp

#endif // EXP_IMPL_HPP
