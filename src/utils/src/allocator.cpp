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
