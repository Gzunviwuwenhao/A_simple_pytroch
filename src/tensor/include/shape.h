#ifndef TENSOR_SHAPE_H
#define TENSOR_SHAPE_H

#include "array.hpp"
#include "base_config.h"

// Only include test_config.h when not building the library
#ifndef MYUTILS_BUILD_LIBRARY
#include "test_config.h"
#endif
// 外部依赖库
#include <cassert> // 添加断言支持
#include <initializer_list>
#include <ostream>
#include <utility>

//

namespace mytensor {
//
using myutils::index_t;
using myutils::IndexArray;
class Shape {
  // friend functions
  friend auto operator<<(std::ostream &os, const Shape &shape) -> std::ostream &;
#ifndef MYUTILS_BUILD_LIBRARY
  friend class myutils::mytest::test_shape;
#endif
  using iterator = index_t *;
  using const_iterator = const index_t *;
  using reference = index_t &;
  using const_reference = const index_t &;
  using value_type = index_t;

  public:
  // constructors
  Shape() = default;
  Shape(std::initializer_list<index_t> ini_list);
  Shape(index_t size);
  Shape(const Shape &other, index_t skip);
  Shape(const index_t *dims, index_t ndim);
  explicit Shape(IndexArray &&other) : m_dims(std::move(other)) {}
  // methods
  [[nodiscard]] auto dsize() const -> index_t; // 计算总元素数量
  [[nodiscard]] auto subsize(index_t start_dim, index_t end_dim) const -> index_t;
  [[nodiscard]] auto subsize(index_t start_dim) const -> index_t;
  auto operator==(const Shape &other) const -> bool;
  auto operator!=(const Shape &other) const -> bool; // 添加不等于操作符
  // operators
  auto operator[](index_t idx) -> reference;
  auto operator[](index_t idx) const -> const_reference;
  // 迭代器支持
  [[nodiscard]] auto begin() -> iterator { return m_dims.begin(); }
  [[nodiscard]] auto begin() const -> const_iterator { return m_dims.begin(); }
  [[nodiscard]] auto cbegin() const -> const_iterator { return m_dims.cbegin(); }
  [[nodiscard]] auto end() -> iterator { return m_dims.end(); }
  [[nodiscard]] auto end() const -> const_iterator { return m_dims.end(); }
  [[nodiscard]] auto cend() const -> const_iterator { return m_dims.cend(); }
  // 容量相关
  [[nodiscard]] auto ndim() const -> index_t { return m_dims.size(); }
  [[nodiscard]] auto size() const -> index_t { return m_dims.size(); }
  [[nodiscard]] auto size(index_t idx) const -> index_t {
    assert(idx < m_dims.size() && "Index out of bounds");
    return m_dims[idx];
  }
  // 删除维度
  void erase(index_t pos) { m_dims.erase(pos); }
  //
  explicit operator const IndexArray &() const { return m_dims; }

  private:
  IndexArray m_dims; // 维度数组
}; // class Shape
//

} // namespace mytensor

#endif // TENSOR_SHAPE_H
