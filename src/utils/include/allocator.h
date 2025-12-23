// src/utils/include/allocator.h
#ifndef UTILS_ALLOCATOR_H
#define UTILS_ALLOCATOR_H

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

#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <utility>

// Only include test_config.h when not building the library
#ifndef MYUTILS_BUILD_LIBRARY
#include "test_config.h"
#endif

namespace myutils {

class CacheAlloc {
  // Declare test fixture class as friend (only in test mode)
#ifndef MYUTILS_BUILD_LIBRARY
  friend class myutils::mytest::Alloc_align_Test;
#endif

  public:
  CacheAlloc(const CacheAlloc &) = delete;
  auto operator=(const CacheAlloc &) -> CacheAlloc & = delete;
  CacheAlloc(CacheAlloc &&) = delete;
  auto operator=(CacheAlloc &&) -> CacheAlloc & = delete;

  // Specialization: trivial types
  class Trivial_Delete_Handler {
public:
    Trivial_Delete_Handler() = default;
    explicit Trivial_Delete_Handler(index_t size) : m_size(size) {};
    void operator()(void *ptr) const {
      deallocate(ptr, m_size); // Release entire array
    }

private:
    index_t m_size;
  };

  // Specialization: non-trivial types
  template <typename T>
  class NonTrivial_Delete_Handler {
public:
    void operator()(T *ptr) const {
      if (ptr) {
        ptr->~T(); // Explicitly call destructor
        deallocate(ptr, sizeof(T));
      }
    }
  };

  // Smart pointer aliases
  template <typename T>
  using UniquePtr = std::unique_ptr<T, Trivial_Delete_Handler>;
  template <typename T>
  using NonUniquePtr = std::unique_ptr<T, NonTrivial_Delete_Handler<T>>;
  template <typename T>
  using SharedPtr = std::shared_ptr<T>;

  // Allocate memory (in object count units)
  template <typename T>
  static auto shared_allocate(index_t num_obj) -> SharedPtr<T> {
    const index_t size = num_obj * sizeof(T);
    void *raw_ptr = allocate(size);
    return SharedPtr<T>(static_cast<T *>(raw_ptr), Trivial_Delete_Handler(num_obj));
  }

  template <typename T>
  static auto unique_allocate(index_t num_obj) -> UniquePtr<T> {
    if (num_obj == 0) {
      return nullptr;
    }
    const index_t size = num_obj * sizeof(T);
    void *raw_ptr = allocate(size);
    return UniquePtr<T>(static_cast<T *>(raw_ptr), Trivial_Delete_Handler(num_obj));
  }

  // Construct objects
  template <typename T, typename... Args>
  static auto shared_construct(Args &&...args) -> SharedPtr<T> {
    void *raw_ptr = allocate(sizeof(T));
    try {
      new (raw_ptr) T(std::forward<Args>(args)...);
    } catch (...) {
      deallocate(raw_ptr, sizeof(T));
      throw;
    }
    return SharedPtr<T>(static_cast<T *>(raw_ptr), NonTrivial_Delete_Handler<T>());
  }
  // 在已分配的内存中构造一个对象
  template <typename T, typename... Args>
  static auto unique_construct(Args &&...args) -> NonUniquePtr<T> {
    void *raw_ptr = allocate(sizeof(T));
    try {
      new (raw_ptr) T(std::forward<Args>(args)...);
    } catch (...) {
      deallocate(raw_ptr, sizeof(T));
      throw;
    }
    return NonUniquePtr<T>(static_cast<T *>(raw_ptr), NonTrivial_Delete_Handler<T>());
  }

  // Check if cache is completely cleared
  static auto is_all_cleared() -> bool;

  // Get memory usage information
  static auto get_used_size() -> index_t;
  static auto get_cached_size() -> index_t;

  // Print information
  static void print_info();

  // Clear cache
  static void clear_cache();

  private:
  CacheAlloc() = default;
  ~CacheAlloc() = default;

  // Singleton pattern, returns the only Alloc instance
  static auto instance() -> CacheAlloc &;

  // Memory allocation and deallocation
  static auto allocate(index_t size) -> void *;
  static void deallocate(void *ptr, index_t size);

  // Memory alignment function
  static auto align_size(index_t size) -> index_t;

  // Find the most suitable cache block
  static auto find_cache_block(index_t size) -> void *;
  static std::function<void(void *)> Deleter_;

  // Use custom deleter to automatically manage memory
  // release, following RAII principle
  using CacheMap = std::multimap<index_t, std::unique_ptr<void, decltype(Deleter_)>>;

  // Mutex to protect thread safety of allocation and
  // deallocation operations
  static std::mutex mutex_;

  static index_t used_size_;

  // Cached memory blocks
  static index_t cached_size_;

  // Memory block cache
  CacheMap m_cache;
}; // class Alloc

} // namespace myutils

#endif // UTILS_ALLOCATOR_H
