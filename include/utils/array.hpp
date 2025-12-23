// utils/src/array.hpp
#ifndef UTIL_ARRAY_DECL_HPP
#define UTIL_ARRAY_DECL_HPP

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
#include <algorithm>
#include <cstddef>
#include <cstring>
#include <initializer_list>
#include <ostream>
#include <stdexcept>
#include <type_traits>

// namespace myutils
namespace myutils {
// forward declaration
template <typename Dtype>
class DynamicArray;
using IndexArray = DynamicArray<index_t>;
using DataArray = DynamicArray<data_t>;

//
template <typename Dtype>

class DynamicArray // stride array
{
  // friend function
  template <typename T>
  friend auto operator<<(std::ostream &os, const DynamicArray<T> &s) -> std::ostream &;

  public:
  using iterator = Dtype *;
  using const_iterator = const Dtype *;
  using reference = Dtype &;
  using const_reference = const Dtype &;
  using value_type = Dtype;
  // 默认构造函数
  explicit DynamicArray();
  // 有参构造函数
  explicit DynamicArray(index_t size);
  // 初始化列表构造函数
  explicit DynamicArray(std::initializer_list<Dtype> init_list);
  // 拷贝构造
  DynamicArray(const DynamicArray<Dtype> &other);
  // 从原始指针构造
  DynamicArray(const Dtype *data, index_t size);
  // 移动构造
  DynamicArray(DynamicArray<Dtype> &&other) noexcept;
  // 析构函数
  ~DynamicArray() = default;
  // 赋值运算符
  auto operator=(const DynamicArray<Dtype> &other) -> DynamicArray<Dtype> &;
  auto operator=(DynamicArray<Dtype> &&other) noexcept -> DynamicArray<Dtype> &;
  // 比较运算符
  auto operator==(const DynamicArray &other) const -> bool;
  auto operator!=(const DynamicArray &other) const -> bool;
  // 迭代器支持
  [[nodiscard]] auto begin() -> iterator { return uptr_.get(); }
  [[nodiscard]] auto begin() const -> const_iterator { return uptr_.get(); }
  [[nodiscard]] auto cbegin() const -> const_iterator { return uptr_.get(); }
  [[nodiscard]] auto end() -> iterator { return uptr_.get() + size_; }
  [[nodiscard]] auto end() const -> const_iterator { return uptr_.get() + size_; }
  [[nodiscard]] auto cend() const -> const_iterator { return uptr_.get() + size_; }
  // 访问元素
  [[nodiscard]] auto operator[](index_t idx) -> reference;
  [[nodiscard]] auto operator[](index_t idx) const -> const_reference;
  [[nodiscard]] auto at(index_t idx) -> reference;
  [[nodiscard]] auto at(index_t idx) const -> const_reference;
  [[nodiscard]] auto front() -> reference { return at(0); }
  [[nodiscard]] auto front() const -> const_reference { return at(0); }
  [[nodiscard]] auto back() -> reference { return at(size_ - 1); }
  [[nodiscard]] auto back() const -> const_reference { return at(size_ - 1); }
  // 容量相关
  [[nodiscard]] auto size() const -> index_t { return size_; }
  [[nodiscard]] auto capacity() const -> index_t { return size_; }
  [[nodiscard]] auto empty() const -> bool { return size_ == 0; }
  // 数据访问
  [[nodiscard]] auto data() -> Dtype * { return uptr_.get(); }
  [[nodiscard]] auto data() const -> const Dtype * { return uptr_.get(); }
  // 修改器
  void resize(index_t new_size);
  void clear();
  void fill(const Dtype &value) { std::fill(begin(), end(), value); }
  void memset(int value);
  void swap(DynamicArray &other) noexcept;

  private:
  index_t size_;                      // element count
  CacheAlloc::UniquePtr<Dtype> uptr_; // unique pointer to the data
}; // class DynamicArray
// 构造函数
template <typename Dtype>
DynamicArray<Dtype>::DynamicArray() : DynamicArray(0) {}

template <typename Dtype>
DynamicArray<Dtype>::DynamicArray(index_t size)
    : size_(size), uptr_([&]() -> decltype(CacheAlloc::UniquePtr<Dtype>()) {
        if (size_ > 0) {
          return CacheAlloc::unique_allocate<Dtype>(size_);
        }
        return nullptr;
      }()) {
  if (size_ < 0) {
    throw std::invalid_argument("Size must be non-negative");
  }
}
// 拷贝构造
template <typename Dtype>
DynamicArray<Dtype>::DynamicArray(const DynamicArray<Dtype> &other) : DynamicArray(other.size_) {
  if (size_ > 0 && std::is_trivial<Dtype>::value) {
    std::memcpy(begin(), other.begin(), size_ * sizeof(Dtype));
  }
}
// 初始化列表构造函数
template <typename Dtype>
DynamicArray<Dtype>::DynamicArray(std::initializer_list<Dtype> init_list)
    : DynamicArray(init_list.size()) {
  if (size_ > 0) {
    std::memcpy(begin(), init_list.begin(), size_ * sizeof(Dtype));
  }
}
// 从原始指针构造
template <typename Dtype>
DynamicArray<Dtype>::DynamicArray(const Dtype *data, index_t size) : DynamicArray(size) {
  if (size_ > 0) {
    std::memcpy(begin(),data,size*sizeof(Dtype));
  }
}
// 移动构造
template <typename Dtype>
DynamicArray<Dtype>::DynamicArray(DynamicArray<Dtype> &&other) noexcept
    : size_(other.size_), uptr_(std::move(other.uptr_)) {
  other.size_ = 0;
  other.uptr_.reset();
}
// 赋值运算符
template <typename Dtype>
auto DynamicArray<Dtype>::operator=(const DynamicArray &other) -> DynamicArray<Dtype> & {
  if (this != &other) {
    DynamicArray<Dtype> temp(other);
    swap(temp);
  }
  return *this;
}
template <typename Dtype>
auto DynamicArray<Dtype>::operator[](index_t idx) -> reference {
  CHECK_IN_RANGE(idx, 0, size_, "Index out of range in operator[]");
  return uptr_.get()[idx];
}
template <typename Dtype>
auto DynamicArray<Dtype>::operator[](index_t idx) const -> const_reference {
  CHECK_IN_RANGE(idx, 0, size_, "Index out of range in operator[]");
  return uptr_.get()[idx];
}
template <typename Dtype>
auto DynamicArray<Dtype>::at(index_t idx) -> reference {
  CHECK_IN_RANGE(idx, 0, size_, "Index out of range in DynamicArray::at(%d)", idx);
  return uptr_.get()[idx];
}
template <typename Dtype>
auto DynamicArray<Dtype>::at(index_t idx) const -> const_reference {
  CHECK_IN_RANGE(idx, 0, size_, "Index out of range in DynamicArray::at(%d)", idx);
  return uptr_.get()[idx];
}
template <typename Dtype>
auto DynamicArray<Dtype>::operator=(DynamicArray &&other) noexcept -> DynamicArray<Dtype> & {
  if (this != &other) {
    size_ = other.size_;
    uptr_ = std::move(other.uptr_);
    other.size_ = 0;
  }
  return *this;
}

// 修改器
template <typename Dtype>
void DynamicArray<Dtype>::resize(index_t new_size) {
  if (static_cast<index_t>(new_size) == static_cast<index_t>(size_)) {
    return;
  }
  DynamicArray<Dtype> temp(new_size);
  // copy the old data to the new array
  auto copy_size = std::min(static_cast<index_t>(size_), new_size);
  if (copy_size > 0) {
    std::memcpy(temp.begin(), begin(), copy_size * sizeof(Dtype));
  }
  swap(temp);
}

template <typename Dtype>
void DynamicArray<Dtype>::memset(int value) {
  static_assert(std::is_trivial<Dtype>::value, "memset can only be used on trivial types");
  std::memset(uptr_.get(), value, size_ * sizeof(Dtype));
}
template <typename Dtype>
void DynamicArray<Dtype>::swap(DynamicArray &other) noexcept {
  std::swap(size_, other.size_);
  std::swap(uptr_, other.uptr_);
}
// comparison operators
template <typename Dtype>
auto DynamicArray<Dtype>::operator==(const DynamicArray &other) const -> bool {
  if (size_ != other.size_) {
    return false;
  }
  if (size_ == 0) {
    return true;
  }
  return std::memcmp(uptr_.get(), other.uptr_.get(), size_ * sizeof(Dtype)) == 0;
}
template <typename Dtype>
auto DynamicArray<Dtype>::operator!=(const DynamicArray &other) const -> bool {
  return !(*this == other);
}
template <typename Dtype>
void DynamicArray<Dtype>::clear() {
  resize(0);
  uptr_.reset();
}
// 非成员swap函数
template <typename Dtype>
void swap(DynamicArray<Dtype> &first, DynamicArray<Dtype> &second) noexcept {
  first.swap(second);
}
template <typename Dtype>
inline auto operator==(std::nullptr_t, const DynamicArray<Dtype> &rhs) -> bool {
  return !rhs.data();
}
template <typename Dtype>
inline auto operator==(const DynamicArray<Dtype> &lhs, std::nullptr_t) -> bool {
  return !lhs.data();
}
template <typename Dtype>
inline auto operator!=(std::nullptr_t, const DynamicArray<Dtype> &rhs) -> bool {
  return rhs.data();
}
template <typename Dtype>
inline auto operator!=(const DynamicArray<Dtype> &lhs, std::nullptr_t) -> bool {
  return lhs.data();
}
template <typename T>
auto operator<<(std::ostream &os, const DynamicArray<T> &s) -> std::ostream & {
  if (s.size() == 0) {
    os << "[]";
    return os;
  }

  os << '[' << s[0];
  for (index_t i = 1; i < s.size(); ++i) {
    os << ", " << s[i];
  }
  os << ']';
  return os;
}
} // namespace myutils

#endif // UTIL_ARRAY_DECL_HPP
