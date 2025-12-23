#ifndef EXP_EXP_HPP
#define EXP_EXP_HPP

#include "allocator.h"
#include "array.hpp"
#include "base_config.h"
#include "exp_impl.hpp"
#include "exp_impl_ptr.hpp"
#include <initializer_list>

namespace myexp {
using namespace myutils;
// forward declaration
template <typename ImplType>
class ExpImplPtr;

template <typename ImplType>
class Exp {
  public:
  constexpr Exp() : impl_ptr(nullptr) {};
  explicit Exp(CacheAlloc::NonUniquePtr<ImplType> &&ptr) : impl_ptr(std::move(ptr)) {}
  //
  auto get_impl_ptr() const -> const ExpImplPtr<ImplType> & { return impl_ptr; }
  //
  auto impl() const -> const ImplType & { return *impl_ptr; }

  // Evaluate the expression at specific indices
  [[nodiscard]] auto eval(myutils::IndexArray &inds) const -> data_t {
    return impl_ptr->eval(inds);
  }

  // Evaluate the expression at a linear index
  [[nodiscard]] auto eval(myutils::index_t idx) const -> data_t { return impl_ptr->eval(idx); }
  [[nodiscard]] auto empty() const -> bool { return *impl_ptr->empty(); }

  protected: // 成员
  ExpImplPtr<ImplType> impl_ptr;
}; // class Exp

template <typename ImplType>
class ExpList {
  public:
  constexpr ExpList() : impl_ptr(nullptr), size_(0) {}
  Explist(index_t size):size_(size)
  explicit ExpList(CacheAlloc::NonUniquePtr<ImplType> &&ptr, index_t size)
      : impl_ptr(std::move(ptr)), size_(size) {}
  ExpList(std::initializer_list<Exp<ImplType>> list) : size_(list.size()), impl_ptr(list.begin()) {}
  explicit ExpList(const ImplType *data, index_t size) : impl_ptr(data), size_(size) {}
  auto get_impl_ptr() const -> const ExpImplPtr<ImplType> & { return impl_ptr; }
  auto impl() const -> const ImplType & { return *impl_ptr; }

  private: // member
  const Exp<ImplType> *impl_ptr;
  index_t size_;
}; // class ExpList
} // namespace myexp

#endif // EXP_EXP_HPP
