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
