#ifndef TENSOR_STORAGE_H
#define TENSOR_STORAGE_H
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
// Only include test_config.h when not building the library
#ifndef MYUTILS_BUILD_LIBRARY
#include "test_config.h"
#endif

// 外部依赖库
#include <atomic>
#include <memory.h>
#include <ostream>

namespace mytensor {
using index_t = myutils::index_t;
using data_t = myutils::data_t;
// class Storage 32 bytes
class Storage {

// 声明测试夹具类为友元
#ifndef MYUTILS_BUILD_LIBRARY
  friend class myutils::mytest::test_storage;
#endif
  friend auto operator<<(std::ostream &os, const Storage &storage)
      -> std::ostream &;
  using iterator = data_t *;
  using const_iterator = const data_t *;
  using reference = data_t &;
  using const_reference = const data_t &;

  public:
  Storage();
  // parameter constructor
  explicit Storage(index_t size);
  // 创建并用指定值填充的存储
  Storage(index_t size, data_t value);
  Storage(const Storage &other, index_t offset);
  Storage(const Storage &other, index_t offset, index_t size);
  // 从现有数据数组创建存储
  Storage(const data_t *data, index_t size);
  // 默认拷贝构造函数
  Storage(const Storage &other) = default;
  // 默认移动构造函数
  Storage(Storage &&other) noexcept;
  // 默认析构函数
  ~Storage() = default;
  // 禁用赋值运算符
  auto operator=(const Storage &other) -> Storage & = delete;
  // 移动赋值运算符
  auto operator=(Storage &&other) noexcept -> Storage &;
  // 常量下标访问
  auto operator[](index_t idx) const -> data_t;
  auto operator[](index_t idx) -> data_t &;
  // iterator support
  [[nodiscard]] auto begin() { return dptr_; }
  [[nodiscard]] auto begin() const { return dptr_; }
  [[nodiscard]] auto cbegin() const { return dptr_; }
  [[nodiscard]] auto end() { return dptr_ + size_; }
  [[nodiscard]] auto end() const { return dptr_ + size_; }
  [[nodiscard]] auto cend() const { return dptr_ + size_; }
  // Capacity
  [[nodiscard]] auto size() const -> index_t { return size_; }
  [[nodiscard]] auto capacity() const -> index_t {
    return bptr_->data_.capacity();
  }
  [[nodiscard]] auto empty() const -> bool { return size_ == 0; }
  [[nodiscard]] auto offset() const -> index_t {
    return dptr_ - bptr_->data_.data();
  }
  // Version control
  [[nodiscard]] auto version() const -> index_t {
    return bptr_->version_.load(std::memory_order_acquire);
  }
  void increment_version() const {
    bptr_->version_.fetch_add(1, std::memory_order_release);
  }
  // Reference count access for testing
  [[nodiscard]] auto use_count() const -> long {
    return bptr_.use_count();
  }
  // 修改器
  void fill(data_t value);
  // Raw data access (use with caution)
  [[nodiscard]] auto data() const -> data_t * { return dptr_; }
  [[nodiscard]] auto data() -> data_t * { return dptr_; }

  private:
  class Vdata {
public:
    // constructor for Vdata
    Vdata(index_t capacity) : data_(capacity) {} // 初始化Data_成员
    //
    std::atomic<index_t> version_{
        0}; // 版本号，使用原子类型确保线程安全
    myutils::DataArray data_;
  };
  // 成员
  // SharedPtr智能指针，管理内存 16 bytes
  myutils::CacheAlloc::SharedPtr<Vdata> bptr_;
  // data pointer 指向实际数据 8 bytes
  data_t *dptr_;
  index_t size_;
}; // class Storage

} // namespace mytensor

#endif // TENSOR_STORAGE_H
