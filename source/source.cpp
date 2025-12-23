 
// src/utils/src/allocator.cpp
// base_config.h
#if defined(__has_include)
#if __has_include("base_config.h") // 开发环境路径（当前目录）
#include "base_config.h"
#elif __has_include("utils/base_config.h") // 安装环境路径
#include "utils/base_config.h"
#elif __has_include("../../utils/include/base_config.h") // 其他可能的路径
#include "../../utils/include/base_config.h"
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
// exception.h
#if defined(__has_include)
#if __has_include("exception.h") // 开发环境路径（当前目录）
#include "exception.h"
#elif __has_include("utils/exception.h") // 安装环境路径
#include "utils/exception.h"
#elif __has_include("include/utils/exception.h") // 其他可能的路径
#include "include/utils/exception.h"
#else
#error "Cannot find exception.h"
#endif
#else
#include "exception.h" // 回退方案
#endif

#include <cstddef>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <memory>
#include <mutex>

// 单例模式，返回唯一的Alloc实例
namespace myutils {

// 静态成员初始化
std::mutex CacheAlloc::mutex_;
index_t CacheAlloc::used_size_ = 0;
index_t CacheAlloc::cached_size_ = 0;
std::function<void(void *)> CacheAlloc::Deleter_ = [](void *ptr) noexcept -> void {
  std::free(ptr);
};

// 内存大小对齐函数
extern "C" auto CacheAlloc::align_size(index_t size) -> index_t {
  if (size <= 0) {
    return 0;
  }
  // 对齐到最接近的2的幂次方
  index_t aligned = 1;
  while (aligned < size) {
    aligned <<= 1; // 左移一位，相当于乘以2
  }
  return aligned;
}

// 线程安全的单例模式实现
extern "C" auto CacheAlloc::instance() -> CacheAlloc & {
  static CacheAlloc alloc;
  return alloc;
}

// 查找最合适的缓存块
auto CacheAlloc::find_cache_block(index_t size) -> void * {
  auto &cache = instance().m_cache;
  index_t aligned_size = align_size(size);
  // 使用lower_bound查找第一个大于等于size的块
  auto iter = cache.lower_bound(aligned_size);
  if (iter != cache.end()) {
    void *result = iter->second.release();
    index_t cached_size = iter->first;
    cache.erase(iter);
    cached_size_ -= cached_size;
    return result;
  }
  return nullptr;
}

// 分配内存
auto CacheAlloc::allocate(index_t size) -> void * {
  std::lock_guard<std::mutex> lock(mutex_);

  if (size <= 0) {
    return nullptr;
  }
  // 对齐内存大小
  index_t aligned_size = align_size(size);
  // std::cout << "Allocating " << aligned_size << " bytes" << std::endl;
  void *result = myutils::CacheAlloc::find_cache_block(size);
  // 缓存中没有合适的内存块，分配新内存
  if (result == nullptr) {
    result = std::malloc(aligned_size); // NOLINT(cppcoreguidelines-no-malloc)
    // CHECK_NOT_NULL(result, "Failed to allocate %zu bytes of memory",
    //                static_cast<size_t>(aligned_size));
  }
  used_size_ += aligned_size;
  return result;
}
// 释放内存
void CacheAlloc::deallocate(void *ptr, index_t size) {
  // thread safety
  std::lock_guard<std::mutex> lock(mutex_);

  if (ptr == nullptr || size <= 0) {
    return;
  }
  // 对齐内存大小
  index_t aligned_size = align_size(size);
  // std::cout << "Deallocating " << aligned_size << " bytes at " << ptr <<
  // std::endl; 将内存块放入缓存
  instance().m_cache.emplace(aligned_size,
                             std::unique_ptr<void, decltype(Deleter_)>(ptr, Deleter_));
  used_size_ -= aligned_size;
  cached_size_ += aligned_size;
}

// 获取已分配内存大小
auto CacheAlloc::get_used_size() -> index_t {
  std::lock_guard<std::mutex> lock(mutex_);
  return used_size_;
}

// 获取缓存内存大小
auto CacheAlloc::get_cached_size() -> index_t {
  std::lock_guard<std::mutex> lock(mutex_);
  return cached_size_;
}

// 检查所有内存是否已经释放
auto CacheAlloc::is_all_cleared() -> bool {
  std::lock_guard<std::mutex> lock(mutex_);
  return used_size_ == 0;
}

// 清空缓存
void CacheAlloc::clear_cache() {
  std::lock_guard<std::mutex> lock(mutex_);
  instance().m_cache.clear();
  cached_size_ = 0;
  CacheAlloc::print_info();
}

// 打印信息
void CacheAlloc::print_info() {

}

} // namespace myutils

#include "shape.h"
#include "base_config.h"
#include <algorithm>
#include <cassert>
#include <cstring>
#include <initializer_list>
#include <ostream>

namespace mytensor {
using myutils::index_t;
Shape::Shape(std::initializer_list<index_t> ini_list) : m_dims(ini_list) {}
Shape::Shape(index_t size) : m_dims(size) {}
Shape::Shape(const Shape &other, index_t skip) : m_dims(other.ndim() - 1) {
  assert(skip < other.ndim() && "Skip index out of bounds");
  index_t idx = 0;
  std::copy_if(other.begin(), other.end(), m_dims.begin(),
               [&idx, skip](myutils::index_t) -> bool { return idx++ != skip; });
}
Shape::Shape(const index_t *dims, index_t ndim) : m_dims(dims, ndim) {}
//
auto Shape::operator[](index_t idx) -> reference {
  assert(idx < m_dims.size() && "Index out of bounds");
  return m_dims[idx];
}
auto Shape::operator[](index_t idx) const -> const_reference {
  assert(idx < m_dims.size() && "Index out of bounds");
  return m_dims[idx];
}
// 计算总元素数量
auto Shape::dsize() const -> index_t {
  if (m_dims.size() == 0) {
    return 0;
  }

  index_t result = 1;
  for (index_t dim : m_dims) {
    result *= dim;
  }
  return result;
}
auto Shape::subsize(index_t start_dim, index_t end_dim) const -> index_t {
  assert(start_dim <= end_dim && "start_dim should be <= end_dim");
  assert(end_dim <= m_dims.size() && "end_dim out of bounds");

  index_t res = 1;
  for (index_t i = start_dim; i < end_dim; ++i) {
    res *= m_dims[i];
  }
  return res;
}
auto Shape::subsize(index_t start_dim) const -> index_t {
  assert(start_dim <= m_dims.size() && "start_dim out of bounds");
  return subsize(start_dim, m_dims.size());
}
auto Shape::operator==(const Shape &other) const -> bool {
  if (this->ndim() != other.ndim()) {
    return false;
  }

  if (m_dims.size() == 0) {
    return true;
  }

  return std::memcmp(m_dims.data(), other.m_dims.data(), m_dims.size() * sizeof(index_t)) == 0;
}
// 添加不等于操作符
auto Shape::operator!=(const Shape &other) const -> bool { return !(*this == other); }
auto operator<<(std::ostream &os, const Shape &s) -> std::ostream & {
  if (s.ndim() == 0) {
    os << "()";
    return os;
  }

  os << '(' << s[0];
  for (index_t i = 1; i < s.ndim(); ++i) {
    os << ", " << s[i];
  }
  os << ")";
  return os;
}
} // namespace mytensor
// exception.h
#include <cstring>
#if defined(__has_include)
#if __has_include("exception.h") // 开发环境路径（当前目录）
#include "exception.h"
#elif __has_include("utils/exception.h") // 安装环境路径
#include "utils/exception.h"
#elif __has_include("include/utils/exception.h") // 其他可能的路径
#include "include/utils/exception.h"
#else
#error "Cannot find exception.h"
#endif
#else
#include "exception.h" // 回退方案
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
// storage.h
#if defined(__has_include)
#if __has_include("storage.h") // 开发环境路径（当前目录）
#include "storage.h"
#elif __has_include("tensor/storage.h") // 安装环境路径
#include "tensor/storage.h"
#elif __has_include("include/tensor/storage.h") // 其他可能的路径
#include "include/tensor/storage.h"
#else
#error "Cannot find storage.h"
#endif
#else
#include "storage.h" // 回退方案
#endif
//
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <utility>

namespace mytensor {
Storage::Storage() : Storage(0) {}
// 参数构造函数
Storage::Storage(index_t size)
    : bptr_(myutils::CacheAlloc::shared_construct<Vdata>(size)), dptr_(bptr_->data_.data()),size_(size) {}
// 从现有存储创建只读视图
Storage::Storage(const Storage &other, index_t offset)
    : Storage(other, offset, other.size() - offset) {}
//
Storage::Storage(const Storage &other, index_t offset, index_t size)
    : bptr_([&other]() -> auto {
        if (other.empty()) {
          throw std::invalid_argument("Cannot create view from empty storage");
        }
        return other.bptr_;
      }()),
      dptr_(other.dptr_+offset),size_(size) {}
//
// 创建并用指定值填充的存储
Storage::Storage(index_t size, data_t value) : Storage(size) {
  std::fill_n(dptr_, size, value);
}
// 从现有数据数组创建存储
Storage::Storage(const data_t *data, index_t size) : Storage(size) {
  CHECK_NOT_NULL(data, "Data pointer cannot be null");
  std::memcpy(begin(), data, size*sizeof(data_t));
}
// 移动赋值运算符
Storage::Storage(Storage &&other) noexcept : bptr_(std::move(other.bptr_)), dptr_(other.dptr_),size_(other.size_) {
  other.dptr_ = {};
}
// 移动赋值运算符
auto Storage::operator=(Storage &&other) noexcept -> Storage & {
  if (this != &other) {
    bptr_ = std::move(other.bptr_);
    dptr_ = other.dptr_;
    other.dptr_ = {};
  }
  return *this;
}
// 常量下标访问
auto Storage::operator[](index_t idx) const -> data_t {
  if (idx >= size_) {
    throw std::out_of_range("Index out of range");
  }
  return dptr_[idx];
}
auto Storage::operator[](index_t idx) -> data_t & {
  if (idx >= size_){
    throw std::out_of_range("Index out of range");
  }
  return dptr_[idx];
}
// Operations
void Storage::fill(data_t value) {
  std::fill_n(dptr_, size_, value);
  increment_version();
}
//
auto operator<<(std::ostream &os, const Storage &storage) -> std::ostream & {
  if (storage.empty()) {
    os << "()";
    return os;
  }

  os << "(";
  for (index_t i = 0; i < storage.size(); ++i) {
    os << storage[i];
    if (i != storage.size() - 1) {
      os << ", ";
    }
  }
  os << ")";
  return os;
}
} // namespace mytensor
// exception.h
#include "tensor_impl.h"
#include "allocator.h"
#include "exception.h"
#include "shape.h"
#include "storage.h"
#include "tensor_func.h"

// 外部依赖库
#include <iostream>
#include <utility>
using namespace myutils::err;
namespace mytensor {
// constructor with storage and shape and stride
/**
 * @brief Construct a new Tensor Impl:: Tensor Impl object
 * @param  storage :
 * @param  shape : the shape of tensor
 * @param  stride :
 * @param  requires_grad
 */
TensorImpl::TensorImpl(Storage storage, Shape shape,
                       IndexArray stride, bool requires_grad)
    : storage_(std::move(storage)), shape_(std::move(shape)),
      stride_(std::move(stride)), requires_grad_(requires_grad) {}
// constructor with storage and shape
/**
 * ******************************************************************
 * @brief Construct a new Tensor Impl:: Tensor Impl object
 * @param  storage
 * @param  shape
 * @param  requires_grad
 * ******************************************************************
 */
TensorImpl::TensorImpl(Storage storage, Shape shape,
                       bool requires_grad)
    : storage_(std::move(storage)), shape_(std::move(shape)),
      stride_([&]() -> IndexArray {
        IndexArray stride(shape_.ndim());
        for (index_t i = 0; i < shape_.ndim(); ++i) {
          stride[i] = shape_[i] == 1 ? 0 : shape_.subsize(i + 1);
        }
        return stride;
      }()),
      requires_grad_(requires_grad) {}
// constructor with data pointer and shape
TensorImpl::TensorImpl(const data_t *data, const Shape &shape,
                       bool requires_grad)
    : TensorImpl(Storage(data, shape.dsize()), shape, requires_grad) {
}
// constructor with shape only, allocate new storage
TensorImpl::TensorImpl(const Shape &shape, bool requires_grad)
    : TensorImpl(Storage(shape.dsize()), shape, requires_grad) {}
// constructor
auto TensorImpl::is_contiguous() const -> bool {
  for (index_t i = 0; i < stride_.size(); ++i) {
    if (stride_[i] != 0 && stride_[i] != shape_.subsize(i + 1)) {
      return false;
    }
  }
  return true;
}
// operator overloading
auto TensorImpl::operator=(const TensorImpl &other) -> TensorImpl & {
  if (is_contiguous()) {
    _assign(storage_, shape_, stride_, other);
  } else {
    _assign_uncontiguous(storage_, shape_, stride_, other);
  }
  return *this;
}
auto TensorImpl::operator=(TensorImpl &&other) noexcept
    -> TensorImpl & {
  if (this != &other) {
    storage_ = std::move(other.storage_);
    shape_ = std::move(other.shape_);
    stride_ = std::move(other.stride_);
    requires_grad_ = other.requires_grad_;
  }
  return *this;
}
auto TensorImpl::item() const -> data_t {
  CHECK_TRUE(ndim() == 1 && size(0) == 1,
             "Only one element tensors can be converted to "
             "scalars");
  return storage_[0];
}
//
auto TensorImpl::operator()(index_t idx) -> data_t & {
  CHECK_TRUE(ndim() == 1, "Only array can be used 'operator(idx)' to "
                          "call the value");
  CHECK_IN_RANGE(idx, 0, size(0), "Index is out of bound");
  return storage_[idx];
}
auto TensorImpl::operator()(index_t idx) const -> data_t {
  CHECK_TRUE(ndim() == 1, "Only array can be used 'operator(idx)' to "
                          "call the value");
  CHECK_IN_RANGE(idx, 0, size(idx), "Index is out of bound");
  return storage_[idx];
}
//
auto TensorImpl::slice(index_t idx, index_t dim) const
    -> NonUniqueptr<TensorImpl> {
  CHECK_IN_RANGE(dim, 0, ndim(), "Dimension out of range");
  CHECK_IN_RANGE(idx, 0, size(dim), "Index is out of bound");
  index_t offset = idx * stride_[dim];
  Storage storage(storage_, offset);
  // new_shape is the same as shape_ except missing the size
  // on #dim dimension, and new_stride is similiar.
  Shape shape(shape_, dim);
  IndexArray stride(shape_.ndim() - 1);
  //
  index_t i = 0;
  for (; i < dim; i++) {
    stride[i] = stride_[i];
  }
  for (; i < stride.size(); i++) {
    stride[i] = stride_[i + 1];
  }
  auto ret_ptr = myutils::CacheAlloc::unique_construct<TensorImpl>(
      std::move(storage), std::move(shape), std::move(stride), false);

  return ret_ptr;
}
auto TensorImpl::slice(index_t start_idx, index_t end_idx,
                       index_t dim) -> NonUniqueptr<TensorImpl> {
  CHECK_IN_RANGE(dim, 0, ndim(),
                 "Dimension out of range (expected to be "
                 "in range of [0, %d), but got %d)",
                 ndim(), dim);
  CHECK_IN_RANGE(start_idx, 0, size(dim),
                 "Index %d is out of bound for dimension "
                 "%d with size %d",
                 start_idx, dim, size(dim));
  CHECK_IN_RANGE(end_idx, 0, size(dim) + 1,
                 "Range end %d is out of bound for "
                 "dimension %d with size %d",
                 end_idx, dim, size(dim));
  // new_dptr = dptr + start_idx * stride_[dim]
  Storage storage(storage_, stride_[dim] * start_idx);
  // new_stride is the same as stride
  IndexArray stride(stride_);
  // new_shape and shape_ are only different on #dim
  // dimension
  Shape shape(shape_);
  shape[dim] = end_idx - start_idx;
  auto ret_ptr = myutils::CacheAlloc::unique_construct<TensorImpl>(
      std::move(storage), std::move(shape), std::move(stride), false);
  return ret_ptr;
}
auto TensorImpl::transpose(index_t dim1, index_t dim2) const
    -> NonUniqueptr<TensorImpl> {
  CHECK_IN_RANGE(dim1, 0, ndim(),
                 "Dimension out of range (expected to be "
                 "in range of [0, %d), but got %d)",
                 ndim(), dim1);
  CHECK_IN_RANGE(dim2, 0, ndim(),
                 "Dimension out of range (expected to be "
                 "in range of [0, %d), but got %d)",
                 ndim(), dim2);
  // new_dptr = dptr
  // Exchange the value in shape_ and stride_ on #dim1 and
  // #dim2
  Shape shape(shape_);
  shape[dim1] = shape_[dim2];
  shape[dim2] = shape_[dim1];

  IndexArray stride(stride_);
  stride[dim1] = stride_[dim2];
  stride[dim2] = stride_[dim1];
  auto ret_ptr = myutils::CacheAlloc::unique_construct<TensorImpl>(
      Storage(storage_), std::move(shape), std::move(stride), false);
  return ret_ptr;
}
auto TensorImpl::view(const Shape &shape) const
    -> NonUniqueptr<TensorImpl> {
  CHECK_TRUE(is_contiguous(),
             "view() is only supported to contiguous tensor");
  CHECK_EQUAL(shape.dsize(), shape_.dsize(),
              "Shape of size %d is invalid for input "
              "tensor with size %d",
              shape.dsize(), shape_.dsize());
  // new_dptr = dptr
  // Just use new shape and adjust stride.
  auto ret_ptr = myutils::CacheAlloc::unique_construct<TensorImpl>(
      storage_, shape, false);
  return ret_ptr;
}
auto TensorImpl::squeeze() const -> NonUniqueptr<TensorImpl> {
  index_t count = 0;
  IndexArray squeeze_dims(ndim());

  for (index_t i = 0; i < shape_.ndim(); i++) {
    if (shape_[i] != 1) {
      squeeze_dims[count++] = shape_[i];
    }
  }
  squeeze_dims.resize(count);
  Shape squeeze_shape(std::move(squeeze_dims));
  return view(squeeze_shape);
}
auto TensorImpl::unsqueeze(index_t dim) const
    -> NonUniqueptr<TensorImpl> {
  index_t new_ndim = ndim() + 1;
  CHECK_IN_RANGE(dim, 0, new_ndim,
                 "Dimension out of range (expected to be "
                 "in range of [0, %d), but got %d)",
                 new_ndim, dim);

  IndexArray unsqueeze_dims(new_ndim); // 使用IndexArray替代原始指针

  index_t i = 0;
  for (; i != dim; i++) {
    unsqueeze_dims[i] = shape_[i];
  }
  unsqueeze_dims[dim] = 1;
  for (i++; i < new_ndim; i++) {
    unsqueeze_dims[i] = shape_[i - 1];
  }
  Shape unsqueeze_shape(std::move(unsqueeze_dims));
  return view(unsqueeze_shape);
}
//
auto TensorImpl::eval(IndexArray &inds) const -> data_t {
  index_t offset = 0;
  for (index_t i = 0; i < ndim(); ++i) {
    offset += inds[i] * stride_[i];
  }
  return storage_[offset];
}
auto TensorImpl::eval(index_t idx) const -> data_t {
  return storage_[idx];
}
/*********************************************************************
 * @brief
 *
 * @return data_t
 * @version 1.0.1
 * @date 2025-11-18
 *********************************************************************/
auto TensorImpl::trace() const -> data_t {
  CHECK_TRUE(ndim() == 2,
             "only martix can be used to claculate trace");
  CHECK_EQUAL(size(0), size(1), "only");
  data_t res = 0;
  for (index_t i = 0; i < size(0); ++i) {
    res += storage_[i * (stride_[0] + 1)];
  }
  return res;
  ;
}
// friend function
auto eye(index_t size) -> NonUniqueptr<TensorImpl> {
  Shape dist_shape({size, size});
  Storage dist_storage(dist_shape.dsize());

  // 初始化所有元素为0
  for (index_t i = 0; i < dist_storage.size(); ++i) {
    dist_storage[i] = 0.0;
  }

  // 设置对角线元素为1
  for (index_t i = 0; i < size; ++i) {
    dist_storage[i * (size + 1)] = 1.0; // 对角线位置：i * (size + 1)
  }

  auto ret_ptr = myutils::CacheAlloc::unique_construct<TensorImpl>(
      std::move(dist_storage), std::move(dist_shape), false);

  return ret_ptr;
}
/**
 * ******************************************************************
 * @brief
 * @param  os :: standard output stream
 * @param  src :: source tensor
 * @return std::ostream&
 * ******************************************************************
 */
auto operator<<(std::ostream &os, const TensorImpl &src)
    -> std::ostream & {
  // Create a copy of the source tensor to avoid modifying the
  // original
  TensorImpl t(src.size(), src.requires_grad());
  t = src;

  std::ios_base::fmtflags flags = os.flags();
  os.setf(std::ios::fixed);
  os.precision(1);
  os << '[';
  if (t.ndim() == 1) {
    os << t(0);
    for (index_t i = 1; i < t.size(0); i++) {
      os << ", " << t(i);
    }
  } else if (t.ndim() == 2) {
    os << *t.slice(0);
    for (index_t i = 1; i < t.size(0); i++) {
      os << ',' << std::endl;
      os << *t.slice(i);
    }
  } else {
    os << *t.slice(0);
    for (index_t i = 1; i < t.size(0); i++) {
      os << ',' << std::endl;
      os << std::endl;
      os << *t.slice(i);
    }
  }
  os << ']';
  os.setf(flags);
  return os;
}
//
} // namespace mytensor
#include "tensor.h"
#include "allocator.h"
#include "exp.hpp"
#include "shape.h"
#include "storage.h"
#include "tensor_impl.h"

// 外部依赖库
#include <ostream>
#include <utility>

namespace mytensor {
// friend function
auto operator<<(std::ostream &out, const Tensor &t) -> std::ostream & {
  return out << *(t.impl_ptr);
}
// default constructor
Tensor::Tensor() : Exp<TensorImpl>(nullptr) {}
// constructor with parameters
Tensor::Tensor(const Storage &storage, const Shape &shape, const IndexArray &stride,
               bool requires_grad)
    : Exp<TensorImpl>(
          CacheAlloc::unique_construct<TensorImpl>(storage, shape, stride, requires_grad)) {}
// constructor with storage and shape
Tensor::Tensor(const Storage &storage, const Shape &shape, bool requires_grad)
    : Exp<TensorImpl>(CacheAlloc::unique_construct<TensorImpl>(storage, shape, requires_grad)) {}
// constructor with data pointer and shape
Tensor::Tensor(const data_t *data, const Shape &shape, bool requires_grad)
    : Exp<TensorImpl>(CacheAlloc::unique_construct<TensorImpl>(data, shape, requires_grad)) {}
// constructor with shape
Tensor::Tensor(const Shape &shape, bool requires_grad)
    : Exp<TensorImpl>(CacheAlloc::unique_construct<TensorImpl>(shape, requires_grad)) {}
// constructor with TensorImpl rvalue
Tensor::Tensor(TensorImpl &&impl)
    : Exp<TensorImpl>(CacheAlloc::unique_construct<TensorImpl>(std::move(impl))) {}
Tensor::Tensor(NonUniqueptr<TensorImpl> &&impl) : Exp<TensorImpl>(std::move(impl)) {}
auto Tensor::ndim() const -> index_t { return impl_ptr->ndim(); }
auto Tensor::size(index_t idx) const -> index_t { return impl_ptr->size(idx); }
auto Tensor::size() const -> const Shape & { return impl_ptr->size(); }
auto Tensor::shape() const -> const Shape & { return impl_ptr->shape(); }
auto Tensor::shape(index_t idx) const -> index_t { return impl_ptr->shape(idx); }
auto Tensor::storage() const -> Storage { return impl_ptr->storage(); }
auto Tensor::offset() const -> index_t { return impl_ptr->offset(); }
auto Tensor::stride() const -> const IndexArray & { return impl_ptr->stride(); }
auto Tensor::version() const -> index_t { return impl_ptr->version(); }
auto Tensor::requires_grad() const -> bool { return impl_ptr->requires_grad(); }
auto Tensor::get_ptr() const -> const TensorImpl * { return impl_ptr.get(); }

auto Tensor::operator()(index_t idx) -> data_t & { return impl_ptr->operator()(idx); }
auto Tensor::operator()(index_t idx) const -> data_t { return impl_ptr->operator()(idx); };

auto Tensor::item() const -> data_t { return impl_ptr->item(); }
auto Tensor::slice(index_t idx, index_t dim) const -> Tensor { return {impl_ptr->slice(idx, dim)}; }
auto Tensor::slice(index_t start_idx, index_t end_idx, index_t dim) -> Tensor {
  return {impl_ptr->slice(start_idx, end_idx, dim)};
}
auto Tensor::transpose(index_t dim1, index_t dim2) const -> Tensor {
  return {impl_ptr->transpose(dim1, dim2)};
}
auto Tensor::view(const Shape &shape) const -> Tensor { return {impl_ptr->view(shape)}; }
auto Tensor::squeeze() const -> Tensor { return {impl_ptr->squeeze()}; }
auto Tensor::unsqueeze(index_t dim) const -> Tensor { return {impl_ptr->unsqueeze(dim)}; }

// member function for expression template
auto Tensor::eval(IndexArray &inds) const -> data_t { return impl_ptr->eval(inds); }
auto Tensor::eval(index_t idx) const -> data_t { return impl_ptr->eval(idx); }
auto Tensor::trace() const -> data_t { return impl_ptr->trace(); }
//
// assignment with expression template

} // namespace mytensor
/*********************************************************************
 * @file umat_impl.cpp
 * @brief
 * @author wwh (617082766@qq.com)
 * @version 1.0.1
 * @date 2025-11-17
 * @copyright Copyright (c) 2025  wuwenhao 617082766@qq.com
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License version
 * 3 as published by the Free Software Foundation.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <http://www.gnu.org/licenses/>
 * -------------------------------------------------------------------
 * Remark
 * -------------------------------------------------------------------
 * Change History :
 * <Date>        |<Version> |<Author>  |Description
 * 2025-11-17    |1.0.1     |Wuwenhao  |Create file
 *********************************************************************/
#include "umat_impl.h"
#include "array.hpp"
#include "elastic.h"
#include "function.h"
#include "material_config.h"
#include "shape.h"
#include "tensor.h"

namespace myumat {
/*********************************************************************
 * @brief
 * @param  stress : A 3×3 second-order stress   tensor
 * @param  strain : A 3×3 second-order strain   tensor
 * @param  dstrain: A 3×3 second-order dstrain  tensor
 * @param  drot   : A 3x3 second-order rotation tensor
 * @param  statev : A state variable array of size NSTATV to be
 * updated by the UMAT,which includes following variables:
 * void_ratio = statev(0) : current void ratio
 * harden     = statev(1) : current hardening parameter
 * Fabric_[0] = statev(2) : fabric evlution F11
 * Fabric_[1] = statev(3) : fabric evlution F22
 * Fabric_[2] = statev(4) : fabric evlution F33
 * Fabric_[3] = statev(5) : fabric evlution F12,F21
 * Fabric_[4] = statev(6) : fabric evlution F13,F31
 * Fabric_[5] = statev(7) : fabric evlution F23,F32
 * @version 1.0.1
 * @date 2025-11-17
 *********************************************************************/
void umat_impl(Tensor &stress, const Tensor &strain,
               const Tensor &dstrain, const Tensor &drot,
               DataArray &statev) {
  // get the state varaiable
  data_t void_ratio = statev[0];
  data_t harden = statev[1];
  data_t Fabric_[9] = {statev[2], statev[5], statev[6],
                       statev[5], statev[3], statev[7],
                       statev[6], statev[7], statev[4]};
  Tensor fabric(static_cast<data_t *>(Fabric_), {3, 3});
  data_t pressure_ini = stress.trace() / 3.0;
  if (pressure_ini < tenso) {

  } else {
    auto dsigde = get_stiffness_matrix(stress, void_ratio);
  }
}
/*********************************************************************
 * @brief: This function is used to convert a stress array
 * into a 3×3 second-order tensor.
 * @param  data: The array pointer is provided by the finite element
 * @param  size: Size of the array
 *
 * @return Tensor: A 3×3 second-order stress tensor
 * @version 1.0.1
 * @date 2025-11-17
 *********************************************************************/
auto convert_stress_to_tensor(data_t *data, int size) -> Tensor {
  Shape shape = {3, 3};

  if (size == 3) {
    data_t temp0[9] = {-data[0], -data[2], 0.0f, -data[2], -data[1],
                       0.0f,     0.0f,     0.0f, 0.0f};
    return {static_cast<data_t *>(temp0), shape};
  } else if (size == 4) {
    data_t temp1[9] = {-data[0], -data[3], 0.0f, -data[3], -data[1],
                       0.0f,     0.0f,     0.0f, -data[2]};
    return {static_cast<data_t *>(temp1), shape};
  } else {
    data_t temp2[9] = {-data[0], -data[3], -data[4],
                       -data[3], -data[1], -data[5],
                       -data[4], -data[5], -data[2]};
    return {static_cast<data_t *>(temp2), shape};
  }
}
/*********************************************************************
 * @brief: This function is used to convert a strain array into
 *         a 3×3 second-order tensor.
 * @param  data: The array pointer is provided by the finite element
 * @param  size: Size of the array
 *
 * @return Tensor: A 3×3 second-order strain tensor
 * @version 1.0.1
 * @date 2025-11-17
 *********************************************************************/
auto convert_strain_to_tensor(data_t *data, int size) -> Tensor {
  Shape shape = {3, 3};
  double two = 2.0f;
  if (size == 3) {
    data_t temp0[9] = {-data[0], -data[2] / two,
                       0.f,      -data[2] / two,
                       -data[1], 0.f,
                       0.f,      0.f,
                       0.f};
    return {static_cast<data_t *>(temp0), shape};
  } else if (size == 4) {
    data_t temp1[9] = {-data[0], -data[3] / two,
                       0.f,      -data[3] / two,
                       -data[1], 0.f,
                       0.f,      0.f,
                       -data[2]};
    return {static_cast<data_t *>(temp1), shape};
  } else {
    data_t temp2[9] = {-data[0],       -data[3] / two, -data[4] / two,
                       -data[3] / two, -data[1],       -data[5] / two,
                       -data[4] / two, -data[5] / two, -data[2]};
    return {static_cast<data_t *>(temp2), shape};
  }
}

} // namespace myumat
/*********************************************************************
 * @file umat.cpp
 * @brief
 * @author wwh (617082766@qq.com)
 * @version 1.0.1
 * @date 2025-11-17
 * @copyright Copyright (c) 2025  wuwenhao 617082766@qq.com
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License version
 * 3 as published by the Free Software Foundation.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <http://www.gnu.org/licenses/>
 * -------------------------------------------------------------------
 * Remark
 * -------------------------------------------------------------------
 * Change History :
 * <Date>        |<Version> |<Author>  |Description
 * 2025-11-17    |1.0.1     |Wuwenhao  |Create file
 *********************************************************************/
#include "array.hpp"
#include "tensor.h"
#include "umat_impl.h"
#include <SMABase/PublicInterfaces/omi_for_c.h>

namespace myumat {
using namespace mytensor;
using namespace myutils;

extern "C" void FOR_NAME(umat, UMAT)(
    double *stress, double *statev, double *ddsdde, double *sse,
    double *spd, double *scd, double *rpl, double *ddsddt,
    double *drplde, double *drpldt, double *strain, double *dstrain,
    double *time, double *dtime, double *temp, double *dtemp,
    double *predef, double *dpred, char *cmname, int *ndi, int *nshr,
    int *ntens, int *nstatv, double *props, int *nprops,
    double *coords, double *drot, double *pnewdt, double *celent,
    double *dfgrd0, double *dfgrd1, int *noel, int *npt, int *layer,
    int *kspt, int *jstep, int *kinc) {
  //
  Tensor stress_ = convert_stress_to_tensor(stress, *ntens);
  Tensor strain_ = convert_strain_to_tensor(strain, *ntens);
  Tensor dstrain_ = convert_strain_to_tensor(dstrain, *ntens);
  Tensor drot_(drot, {3, 3});
  DataArray statev_(statev, *nstatv);
  DataArray props_(props, *nprops);
  umat_impl(stress_, strain_, dstrain_, drot_, statev_);
}

} // namespace myumat