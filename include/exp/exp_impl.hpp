#ifndef EXP_IMPL_HPP
#define EXP_IMPL_HPP
// base_config.h
#if defined(__has_include)
#if __has_include("base_config.h") // 开发环境路径（当前目录）
#include "base_config.h"
#elif __has_include("utils/base_config.h") // 安装环境路径
#include "utils/base_config.h"
#elif __has_include("include/utils/base_config.h") // 其他可能的路径
#include "include/utils/base_config.h"
#else
#error "Cannot find base_config.h"
#endif
#else
#include "base_config.h" // 回退方案
#endif
// allocator.h
#if defined(__has_include)
#if __has_include("allocator.h") // 开发环境路径（当前目录）
#include "allocator.h"
#elif __has_include("utils/allocator.h") // 安装环境路径
#include "utils/allocator.h"
#elif __has_include("include/utils/allocator.h") // 其他可能的路径
#include "include/utils/allocator.h"
#else
#error "Cannot find allocator.h"
#endif
#else
#include "allocator.h" // 回退方案
#endif
// array.hpp
#if defined(__has_include)
#if __has_include("array.hpp") // 开发环境路径（当前目录）
#include "array.hpp"
#elif __has_include("utils/array.hpp") // 安装环境路径
#include "utils/array.hpp"
#elif __has_include("include/utils/array.hpp") // 其他可能的路径
#include "include/utils/array.hpp"
#else
#error "Cannot find array.hpp"
#endif
#else
#include "array.hpp" // 回退方案
#endif
#include <atomic>
#include <mutex>

namespace myexp {
// forward declaration
template <typename ImplType>
class ExpImpl;
template <typename ImplType> // ImplType = Tensorimpl
class ExpImplPtr;
template <typename ImplType>
using OperandImplPtr = ExpImplPtr<ImplType>;
template <typename Opt, typename OIType>
class UnaryExpImpl;
template <typename Opt, typename LI, typename RI>
class BinaryExpImpl;
//
using myutils::CacheAlloc;
using myutils::data_t;
using myutils::index_t;
using myutils::IndexArray;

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
    std::lock_guard<std::mutex>  lock(other.mtx_);
  }
  // move constructor
  ExpImpl(ExpImpl<ImplType> &&other) noexcept : deleter_(std::move(other.deleter_)) {
    ref_count_.store(other.ref_count_.load(std::memory_order_relaxed), std::memory_order_relaxed);
    std::lock_guard<std::mutex>  lock(other.mtx_);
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

/**
 * ******************************************************************
 * @brief  继承一个计数器，拥有统计指针使用次数的功能和访问权限
 *
 * @tparam Opt
 * @tparam OIType
 *
 * ******************************************************************
 */
template <typename Opt, typename OI> // OIType = OperandImplType
class UnaryExpImpl : public ExpImpl<UnaryExpImpl<Opt, OI>> {
  public:
  explicit UnaryExpImpl(const OperandImplPtr<OI> &ptr, data_t scalar)
      : operand_ptr(ptr), scalar_(scalar) {}
  // CRTP funcitons inline definitions
  [[nodiscard]] auto ndim() const -> index_t { return Opt::ndim(*operand_ptr); }
  [[nodiscard]] auto size(index_t idx) const -> index_t { return Opt::size(idx, *operand_ptr); }
  [[nodiscard]] auto size() const -> auto { return Opt::size(*operand_ptr); }

  [[nodiscard]] auto eval(IndexArray &inds) const -> data_t {
    return Opt::map(inds, *operand_ptr, scalar_);
  }
  [[nodiscard]] auto eval(index_t idx) const -> data_t {
    return Opt::map(idx, *operand_ptr, scalar_);
  }
  [[nodiscard]] auto requires_grad() const -> bool { return operand_ptr->requires_grad(); }

  private:
  OperandImplPtr<OI> operand_ptr;
  data_t scalar_{1};
};
/**
 * ******************************************************************
 * @brief
 * @tparam Opt :
 * @tparam LI : LhsImplType
 * @tparam RI : RhsImplType
 * ******************************************************************
 */
template <typename Opt, typename LI, typename RI>
class BinaryExpImpl : public ExpImpl<BinaryExpImpl<Opt, LI, RI>> {
  public:
  BinaryExpImpl(const OperandImplPtr<LI> &lhs_ptr, const OperandImplPtr<RI> &rhs_ptr)
      : lhs_ptr_(lhs_ptr), rhs_ptr_(rhs_ptr) {}

  [[nodiscard]] auto ndim() const -> index_t { return Opt::ndim(*lhs_ptr_, *rhs_ptr_); }
  [[nodiscard]] auto size(index_t idx) const -> index_t {
    return Opt::size(idx, *lhs_ptr_, *rhs_ptr_);
  }
  [[nodiscard]] auto size() const -> auto { return Opt::size(*lhs_ptr_, *rhs_ptr_); }
  auto eval(IndexArray &inds) const -> data_t { return Opt::map(inds, *lhs_ptr_, *rhs_ptr_); }
  [[nodiscard]] auto requires_grad() const -> bool {
    return lhs_ptr_->requires_grad() || rhs_ptr_->requires_grad();
  }

  private:
  OperandImplPtr<LI> lhs_ptr_;
  OperandImplPtr<RI> rhs_ptr_;
};

} // namespace myexp

#endif // EXP_IMPL_HPP
