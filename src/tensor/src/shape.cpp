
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
