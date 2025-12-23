#ifndef TENSOR_TENSOR_H
#define TENSOR_TENSOR_H
#include "allocator.h"
#include "exp.hpp"
#include "shape.h"
#include "storage.h"
#include "tensor_impl.h"
#include "test_config.h"
#include <ostream>

namespace mytensor {
// class
class Tensor final : public myexp::Exp<TensorImpl> {
  // friend function
  friend class myutils::mytest::test_tensor;
  friend auto operator<<(std::ostream &out, const Tensor &t) -> std::ostream &;

  public:
  // default constructor
  /*implict*/ Tensor();
  // constructor with parameters
  Tensor(const Storage &storage, const Shape &shape, const IndexArray &stride,
         bool requires_grad = false);
  // constructor with storage and shape
  Tensor(const Storage &storage, const Shape &shape, bool requires_grad = false);
  // constructor with data pointer and shape
  Tensor(const data_t *data, const Shape &shape, bool requires_grad = false);
  // constructor with shape
  Tensor(const Shape &shape, bool requires_grad = false);
  // constructor with TensorImpl rvalue
  Tensor(TensorImpl &&impl);
  Tensor(NonUniqueptr<TensorImpl> &&impl);
  // constructor from expression template
  template <typename ImplType>
  Tensor(const Exp<ImplType> &exp_impl);
  // copy constructor
  Tensor(Tensor &other) = default;
  // move constructor
  Tensor(Tensor &&other) = default;
  // destructor
  ~Tensor() = default;
  // overloading operator
  auto operator=(Tensor const &other) -> Tensor & = default;
  auto operator=(Tensor &&other) noexcept -> Tensor & = default;
  // CRTP interface (inline function)
  [[nodiscard]] auto ndim() const -> index_t;
  [[nodiscard]] auto size(index_t idx) const -> index_t;
  [[nodiscard]] auto size() const -> const Shape &;
  [[nodiscard]] auto shape() const -> const Shape &;
  [[nodiscard]] auto shape(index_t idx) const -> index_t;
  [[nodiscard]] auto storage() const -> Storage;
  [[nodiscard]] auto offset() const -> index_t;
  [[nodiscard]] auto stride() const -> const IndexArray &;
  [[nodiscard]] auto version() const -> index_t;
  [[nodiscard]] auto requires_grad() const -> bool;
  [[nodiscard]] auto get_ptr() const -> const TensorImpl *;
  // other method
  [[nodiscard]] auto is_contiguous() const -> bool { return impl_ptr->is_contiguous(); }
  // visit element
  auto operator()(index_t idx) -> data_t &;
  auto operator()(index_t idx) const -> data_t;
  template <typename... Args>
  auto operator()(Args &&...args) -> data_t &;
  template <typename... Args>
  auto operator()(Args &&...args) const -> data_t;
  // transform tensor to scalar
  [[nodiscard]] auto item() const -> data_t;
  [[nodiscard]] auto slice(index_t idx, index_t dim = 0) const -> Tensor;
  [[nodiscard]] auto slice(index_t start_idx, index_t end_idx, index_t dim) -> Tensor;
  [[nodiscard]] auto transpose(index_t dim1, index_t dim2) const -> Tensor;
  [[nodiscard]] auto view(const Shape &shape) const -> Tensor;

  [[nodiscard]] auto squeeze() const -> Tensor;
  [[nodiscard]] auto unsqueeze(index_t dim) const -> Tensor;
  // template <typename... Args>
  // auto premute(Args... indices) const -> Tensor;
  // member function for expression template
  [[nodiscard]] auto eval(IndexArray &inds) const -> data_t;
  [[nodiscard]] auto eval(index_t idx) const -> data_t;
  template <typename ImplType>
  auto operator=(const Exp<ImplType> &exp_impl) -> Tensor &;
  // template <typename ImplType>
  // auto operator+=(const ImplType &exp_impl) -> Tensor &;
  auto trace() const -> data_t;
}; // class Tensor

// template <TensorIndex... Args> auto Tensor::premute(Args...
// indices) const -> Tensor {}
template <typename ImplType>
Tensor::Tensor(const Exp<ImplType> &exp)
    : Exp<TensorImpl>(CacheAlloc::unique_construct<TensorImpl>(exp.impl())) {}
//
template <typename ImplType>
auto Tensor::operator=(const Exp<ImplType> &exp_impl) -> Tensor & {
  impl_ptr->operator=(exp_impl.impl());
  return *this;
}
// template <typename ImplType> auto Tensor::operator+=(const ImplType
// &exp_impl) -> Tensor & {}
template <typename... Args>
auto Tensor::operator()(Args &&...args) -> data_t & {
  return impl_ptr->operator()(std::forward<Args>(args)...);
};
template <typename... Args>
auto Tensor::operator()(Args &&...args) const -> data_t {
  return impl_ptr->operator()(std::forward<Args>(args)...);
};
} // namespace mytensor

#endif // TENSOR_TENSOR_H
