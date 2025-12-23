#ifndef EXP_IMPL_PTR_HPP
#define EXP_IMPL_PTR_HPP
// exp_impl.hpp
#if defined(__has_include)
#if __has_include("exp_impl.hpp") // 开发环境路径（当前目录）
#include "exp_impl.hpp"
#elif __has_include("exp/exp_impl.hpp") // 安装环境路径
#include "exp/exp_impl.hpp"
#elif __has_include("include/exp/exp_impl.hpp") // 其他可能的路径
#include "include/exp/exp_impl.hpp"
#else
#error "Cannot find exp_impl.hpp"
#endif
#else
#include "exp_impl.hpp" // 回退方案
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
using namespace myutils;

namespace myexp {
// 向前声明
template <typename ImplType>
class ExpImpl;
//
template <typename ImplType> // ImplType = Tensorimpl
class ExpImplPtr {
  public:
  // Default constructor
  ExpImplPtr();
  //
  ExpImplPtr(CacheAlloc::NonUniquePtr<ImplType> &&ptr);
  // Constructor from raw pointer
  explicit ExpImplPtr(ImplType *const &ptr);
  // Copy constructor
  ExpImplPtr(const ExpImplPtr &other);
  // Move constructor
  ExpImplPtr(ExpImplPtr &&other) noexcept;
  // destructor function
  ~ExpImplPtr();
  //
  auto operator=(const ExpImplPtr &other) -> ExpImplPtr &;
  //
  auto operator=(ExpImplPtr &&other) noexcept -> ExpImplPtr &;
  // 通过 static_cast 提供类型安全的访问
  auto get() const -> ImplType * { return static_cast<ImplType *>(ptr_); }
  auto operator->() const -> ImplType * { return static_cast<ImplType *>(ptr_); }
  auto operator*() const -> const ImplType & { return *static_cast<ImplType *>(ptr_); }
  explicit operator bool() const { return ptr_ != nullptr; }

  private:
  ExpImpl<ImplType> *ptr_; // 存储基类指针                         //
}; // class ExpImplPtr
//
//  The implementation of ExpImplPtr
template <typename ImplType>
ExpImplPtr<ImplType>::ExpImplPtr() : ptr_(nullptr) {}
template <typename ImplType>
ExpImplPtr<ImplType>::ExpImplPtr(ImplType *const &ptr) : ptr_(ptr) {
  if (ptr_) {
    ptr_->inc_ref_count();
  }
}
template <typename ImplType>
ExpImplPtr<ImplType>::ExpImplPtr(CacheAlloc::NonUniquePtr<ImplType> &&ptr)
    : ptr_(std::move(ptr).release()) {
  if (ptr_) {
    ptr_->inc_ref_count();
  }
}
template <typename ImplType>
ExpImplPtr<ImplType>::ExpImplPtr(const ExpImplPtr &other) : ptr_(other.ptr_) {
  if (ptr_) {
    ptr_->inc_ref_count();
  }
}
template <typename ImplType>
ExpImplPtr<ImplType>::ExpImplPtr(ExpImplPtr &&other) noexcept : ptr_(other.ptr_) {
  other.ptr_ = nullptr;
}
// 析构函数
template <typename ImplType>
ExpImplPtr<ImplType>::~ExpImplPtr() {
  if (ptr_) {
    ptr_->dec_ref_count();
  }
}
template <typename ImplType>
auto ExpImplPtr<ImplType>::operator=(const ExpImplPtr &other) -> ExpImplPtr<ImplType> & {
  if (this != &other) {
    if (ptr_) {
      ptr_->dec_ref_count();
    }
    ptr_ = other.ptr_;
    if (ptr_) {
      ptr_->inc_ref_count();
    }
  }
  return *this;
}
template <typename ImplType>
auto ExpImplPtr<ImplType>::operator=(ExpImplPtr &&other) noexcept -> ExpImplPtr<ImplType> & {
  if (this != &other) {
    if (ptr_) {
      ptr_->dec_ref_count();
    }
    ptr_ = other.ptr_;
  }
  return *this;
}
} // namespace myexp
#endif // EXP_IMPL_PTR_HPP
