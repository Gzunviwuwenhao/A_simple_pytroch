#ifndef TENSOR_TENSOR_IMPL_H
#define TENSOR_TENSOR_IMPL_H

// 构建类型检测 - 使用 CMake 传递的宏
#ifndef TENSOR_DEBUG_BUILD
#define TENSOR_DEBUG_BUILD 1
#endif

#ifndef TENSOR_RELEASE_BUILD
#define TENSOR_RELEASE_BUILD 0
#endif

// 根据构建类型包含不同的头文件
#if TENSOR_DEBUG_BUILD
// Debug 版本包含 - 使用 src 目录下的头文件
#include "allocator.h"
#include "exp.hpp"
#include "exp_impl.hpp"
#include "shape.h"
#include "storage.h"
#include "tensor_func.h"
// Debug 版本额外的包含
#include <cassert>
#include <iostream>
#else
// Release 版本包含 - 使用 include 目录下的头文件
#include "exp/exp.hpp"
#include "exp/exp_impl.hpp"
#include "tensor/shape.h"
#include "tensor/storage.h"
#include "tensor/tensor_func.h"
#include "utils/allocator.h"
#endif

// standard library
#include <limits>
#include <ostream>
#include <stdexcept>

//
namespace mytensor {
using namespace myutils;
// forward declaration
template <class T>
using NonUniqueptr = myutils::CacheAlloc::NonUniquePtr<T>;
//
class TensorImpl : public myexp::ExpImpl<TensorImpl> {
  // friend functions
  friend class myexp::ExpImplPtr<TensorImpl>;
  friend auto operator<<(std::ostream &os, const TensorImpl &src) -> std::ostream &;

  public:
  // constructor with storage and shape and stride
  TensorImpl(Storage storage, Shape shape, IndexArray stride, bool requires_grad = false);
  // constructor with storage and shape
  TensorImpl(Storage storage, Shape shape, bool requires_grad = false);
  // constructor with data pointer and shape
  TensorImpl(const data_t *data, const Shape &shape, bool requires_grad = false);
  // constructor with shape only, allocate new storage
  explicit TensorImpl(const Shape &shape, bool requires_grad = false);
  // copy constructor
  TensorImpl(const TensorImpl &other) = delete;
  template <typename ImplType>
  explicit TensorImpl(const ImplType &impl);
  // move constructor
  TensorImpl(TensorImpl &&other) = default;
  // destructor function
  ~TensorImpl() = default;

  // CRTP interface (inline function)
  [[nodiscard]] auto ndim() const -> index_t { return shape_.ndim(); }
  [[nodiscard]] auto size(index_t idx) const -> index_t { return shape_.size(idx); }
  [[nodiscard]] auto size() const -> const Shape & { return shape_; }
  [[nodiscard]] auto shape() const -> const Shape & { return shape_; }
  [[nodiscard]] auto shape(index_t idx) const -> index_t { return shape_.size(idx); }
  [[nodiscard]] auto storage() const -> Storage { return storage_; }

  [[nodiscard]] auto offset() const -> index_t { return storage_.offset(); }
  [[nodiscard]] auto stride() const -> const auto & { return stride_; }
  [[nodiscard]] auto version() const -> index_t { return storage_.version(); }
  [[nodiscard]] auto requires_grad() const -> bool { return requires_grad_; }
  // other method
  [[nodiscard]] auto is_contiguous() const -> bool;
  // operator overloading
  auto operator=(const TensorImpl &other) -> TensorImpl &;
  auto operator=(TensorImpl &&other) noexcept -> TensorImpl &;
  // 使用operator()实现(2,3,4)语法（NumPy风格）
  template <typename... Args>
  auto operator()(Args... indices) -> data_t &;
  template <typename... Args>
  auto operator()(Args... indices) const -> data_t;
  //
  auto operator()(index_t idx) -> data_t &;
  auto operator()(index_t idx) const -> data_t;
  // transform tensor to scalar
  auto item() const -> data_t;
  //
  auto slice(index_t idx, index_t dim = 0) const -> NonUniqueptr<TensorImpl>;
  auto slice(index_t start_idx, index_t end_idx, index_t dim) -> NonUniqueptr<TensorImpl>;

  auto transpose(index_t dim1, index_t dim2) const -> NonUniqueptr<TensorImpl>;
  auto view(const Shape &shape) const -> NonUniqueptr<TensorImpl>;

  auto squeeze() const -> NonUniqueptr<TensorImpl>;
  auto unsqueeze(index_t dim) const -> NonUniqueptr<TensorImpl>;
  // template <typename ... Args>
  // auto premute(Args... indices) const -> NonUniqueptr<TensorImpl>;
  // member function for expression template
  auto eval(IndexArray &inds) const -> data_t;
  auto eval(index_t idx) const -> data_t;
  // assignment with expression template
  template <typename ImplType>
  auto operator=(const ImplType &exp_impl) -> TensorImpl &;
  // template <typename ImplType>
  // auto operator+=(const ImplType &exp_impl) -> TensorImpl &;
  // tensor initialize methods
  // 矩阵的迹
  auto trace() const -> data_t;

  private:
  Storage storage_;   // base pointer and data pointer
  Shape shape_;       // shape of the tensor
  IndexArray stride_; // stride of the tensor
  //
  bool requires_grad_; // whether requires gradient
}; // class TensorImpl
template <typename ImplType>
TensorImpl::TensorImpl(const ImplType &impl) : TensorImpl(impl.size()) {
  this->operator=(impl);
}
template <typename... Args>
auto TensorImpl::operator()(Args... indices) -> data_t & {
  // 安全的转换，确保不会丢失数据或出现负数
  auto safe_convert = [](auto value) -> index_t {
    CHECK_IN_RANGE(value, INDEX_MIN, INDEX_MAX, "Value is out of range");
    return static_cast<index_t>(value);
  };
  // 检查维度匹配
  CHECK_EQUAL(ndim(), sizeof...(Args), "Invalid %dD indices for %dD tensor", sizeof...(Args),
              ndim());
  index_t offset = _calculate_index(shape_, stride_, safe_convert(indices)...);

  storage_.increment_version();
  return storage_[offset];
}

template <typename... Args>
auto TensorImpl::operator()(Args... indices) const -> data_t {
  // 安全的转换，确保不会丢失数据或出现负数
  auto safe_convert = [](auto value) -> index_t {
    CHECK_IN_RANGE(value, INDEX_MIN, INDEX_MAX, "Value is out of range");
    return static_cast<index_t>(value);
  };
  // 检查维度匹配
  CHECK_EQUAL(ndim(), sizeof...(Args), "Invalid %dD indices for %dD tensor", sizeof...(Args),
              ndim());
  index_t offset = _calculate_index(shape_, stride_, safe_convert(indices)...);

  return storage_[offset];
}
template <typename ImplType>
auto TensorImpl::operator=(const ImplType &exp_impl) -> TensorImpl & {
  // CHECK_EXP_SAME_SHAPE(*this, exp_impl);
  if (is_contiguous())
    _assign(storage_, shape_, stride_, exp_impl);
  else
    _assign_uncontiguous(storage_, shape_, stride_, exp_impl);
  return *this;
}

auto eye(index_t size) -> NonUniqueptr<TensorImpl>;
} // namespace mytensor

#endif // TENSOR_TENSOR_IMPL_H
