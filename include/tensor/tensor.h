#ifndef TENSOR_TENSOR_H
#define TENSOR_TENSOR_H
// allocator.h
#if defined(__has_include)
#if __has_include("allocator.h") // 开发环境路径（当前目录）
#include "allocator.h"
#elif __has_include("utils/allocator.h") // 安装环境路径
#include "utils/allocator.h"
#elif __has_include("../../utils/include/allocator.h") // 项目路径
#include "../../utils/include/allocator.h"
#else
#error "Cannot find allocator.h"
#endif
#else
#include "allocator.h" // 回退方案
#endif
// storage.h
#if defined(__has_include)
#if __has_include("storage.h") // 开发环境路径（当前目录）
#include "storage.h"
#elif __has_include("tensor/storage.h") // 安装环境路径
#include "tensor/storage.h"
#elif __has_include("../../tensor/include/storage.h") // 其他可能的路径
#include "../../tensor/include/storage.h"
#else
#error "Cannot find storage.h"
#endif
#else
#include "storage.h" // 回退方案
#endif
// shape.h
#if defined(__has_include)
#if __has_include("shape.h") // 开发环境路径（当前目录）
#include "shape.h"
#elif __has_include("tensor/shape.h") // 安装环境路径
#include "tensor/shape.h"
#elif __has_include("../../tensor/include/shape.h") // 其他可能的路径
#include "../../tensor/include/shape.h"
#else
#error "Cannot find shape.h"
#endif
#else
#include "shape.h" // 回退方案
#endif
// tensor_impl.h
#if defined(__has_include)
#if __has_include("tensor_impl.h") // 开发环境路径（当前目录）
#include "tensor_impl.h"
#elif __has_include("tensor/tensor_impl.h") // 安装环境路径
#include "tensor/tensor_impl.h"
#elif __has_include("../../tensor/include/tensor_impl.h") // 其他可能的路径
#include "../../tensor/include/tensor_impl.h"
#else
#error "Cannot find tensor_impl.h"
#endif
#else
#include "tensor_impl.h" // 回退方案
#endif
// exp.hpp
#if defined(__has_include)
#if __has_include("exp.hpp") // 开发环境路径（当前目录）
#include "exp.hpp"
#elif __has_include("exp/exp.hpp") // 安装环境路径
#include "exp/exp.hpp"
#elif __has_include("../../exp/include/exp.hpp") // 其他可能的路径
#include "../../exp/include/exp.hpp"
#else
#error "Cannot find exp.hpp"
#endif
#else
#include "exp.hpp" // 回退方案
#endif
#include <ostream>

// Only include test_config.h when not building the library
#ifndef MYUTILS_BUILD_LIBRARY
#include "test_config.h"
#endif

using TensorImpl = mytensor::TensorImpl;

// forward declaration
template class myexp::Exp<TensorImpl>;
template class myexp::ExpImplPtr<TensorImpl>;
// class
namespace mytensor {

class Tensor : public myexp::Exp<TensorImpl> {
  // friend function
#ifndef MYUTILS_BUILD_LIBRARY
  friend class myutils::mytest::test_tensor;
#endif
  friend auto operator<<(std::ostream &out, const Tensor &t) -> std::ostream &;

  public:
  // default constructor
  Tensor();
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
  template <typename ... Args>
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
  // assignment with expression template
  template <typename ImplType>
  auto operator=(const Exp<ImplType> &exp_impl) -> Tensor &;
  // template <typename ImplType>
  // auto operator+=(const ImplType &exp_impl) -> Tensor &;
}; // class Tensor
// template <TensorIndex... Args> auto Tensor::premute(Args... indices) const -> Tensor {}
template <typename ImplType>
Tensor::Tensor(const Exp<ImplType> &exp)
    : Exp<TensorImpl>(CacheAlloc::unique_construct<TensorImpl>(exp.impl())) {}
//
template <typename ImplType>
auto Tensor::operator=(const Exp<ImplType> &exp_impl) -> Tensor & {
  impl_ptr->operator=(exp_impl.impl());
  return *this;
}
// template <typename ImplType> auto Tensor::operator+=(const ImplType &exp_impl) -> Tensor & {}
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
