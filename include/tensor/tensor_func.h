#ifndef TENSOR_TENSOR_FUNC_H
#define TENSOR_TENSOR_FUNC_H
// exception.h
#include "exception.h"
#include "storage.h"
#include "shape.h"
#include <cstddef>
#include <utility>


namespace mytensor {
template <typename ImplType>
void _assign(Storage &dist_storage, const Shape &dist_shape, const IndexArray &dist_stride,
             const ImplType &src_exp);
template <typename ImplType>
void _assign_uncontiguous(Storage &dist_storage, const Shape &dist_shape,
                          const IndexArray &dist_stride, const ImplType &src_exp);
template <typename ImplType>
void _inplacement_add(Storage &dist_storage, const Shape &dist_shape, const IndexArray &dist_stride,
                      const ImplType &src_exp);
template <typename ImplType>
void _inplacement_add_uncontiguous(Storage &dist_storage, const Shape &dist_shape,
                                   const IndexArray &dist_stride, const ImplType &src_exp);
//
template <size_t... I, typename... Indices>
auto _array_multiply(std::index_sequence<I...> /*unused*/, const Shape &shape,
                     const IndexArray &stride, Indices... indices) -> index_t;
template <typename... Args>
auto _calculate_index(const Shape &shape, const IndexArray &stride, Args... indices) -> index_t;

//
template <class ImplType>
void _assign(Storage &dist_storage, const Shape &dist_shape, const IndexArray &dist_stride,
             const ImplType &src_exp) {
  IndexArray inds(dist_shape.ndim());
  for (index_t i = 0; i < dist_shape.dsize(); ++i) {
    for (index_t ii = i, j = 0; j < dist_shape.ndim(); ++j) {
      if (dist_stride[j] != 0) {
        inds[j] = ii / dist_stride[j];
        ii %= dist_stride[j];
      } else {
        inds[j] = 0;
      }
    }
    dist_storage[i] = src_exp.eval(inds);
  }
}

template <typename ImplType>
void _assign_uncontiguous(Storage &dist_storage, const Shape &dist_shape,
                          const IndexArray &dist_stride, const ImplType &src_exp) {
  IndexArray inds(dist_shape.ndim());
  IndexArray cur(dist_shape.ndim());
  index_t idx = 0;
  cur.memset(0);

  while (true) {
    if (idx == dist_shape.ndim()) {
      --idx;
      index_t offset = 0;
      for (index_t i = 0; i < inds.size(); ++i)
        offset += dist_stride[i] * inds[i];
      dist_storage[offset] = src_exp.eval(inds);
    } else {
      while (idx < dist_shape.ndim() && cur[idx] == dist_shape[idx]) {
        cur[idx] = 0;
        --idx;
      }
      if (idx > dist_shape.ndim())
        break;

      inds[idx] = cur[idx];
      ++cur[idx];
      ++idx;
    }
  }
}

template <typename ImplType>
void _inplacement_add(Storage &dist_storage, const Shape &dist_shape, const IndexArray &dist_stride,
                      const ImplType &src_exp) {
  IndexArray inds(dist_shape.ndim());
  for (index_t i = 0; i < dist_shape.dsize(); ++i) {
    for (index_t ii = i, j = 0; j < dist_shape.ndim(); ++j) {
      if (dist_stride[j] != 0) {
        inds[j] = ii / dist_stride[j];
        ii %= dist_stride[j];
      } else {
        inds[j] = 0;
      }
    }
    dist_storage[i] += src_exp.eval(inds);
  }
}
template <typename ImplType>
void _inplacement_add_uncontiguous(Storage &dist_storage, const Shape &dist_shape,
                                   const IndexArray &dist_stride, const ImplType &src_exp) {
  IndexArray inds(dist_shape.ndim());
  IndexArray cur(dist_shape.ndim());
  index_t idx = 0;
  cur.memset(0);

  while (true) {
    if (idx == dist_shape.ndim()) {
      --idx;
      index_t offset = 0;
      for (index_t i = 0; i < inds.size(); ++i)
        offset += dist_stride[i] * inds[i];
      dist_storage[offset] = src_exp.eval(inds);
    } else {
      while (idx < dist_shape.ndim() && cur[idx] == dist_shape[idx]) {
        cur[idx] = 0;
        --idx;
      }
      if (idx > dist_shape.ndim())
        break;

      inds[idx] = cur[idx];
      ++cur[idx];
      ++idx;
    }
  }
}
template <size_t... I, typename... Indices>
auto _array_multiply(std::index_sequence<I...> /*unused*/, const Shape &shape,
                     const IndexArray &stride, Indices... indices) -> index_t {
  auto checked_multiply = [&](size_t i, auto idx) -> auto {
    CHECK_IN_RANGE(idx, 0, shape[i],
                   "Index %d is out of bound for dimension "
                   "%d with size %d",
                   idx, i, shape[i]);
    return static_cast<index_t>(idx) * stride[i];
  };

  // C++14 兼容：利用 braced-init-list 展开并累加（保证从左到右求值）
  index_t result = 0;
  (void)std::initializer_list<int>{ (result += checked_multiply(I, indices), 0)... };
  return result;
}
template <typename... Args>
auto _calculate_index(const Shape &shape, const IndexArray &stride, Args... indices) -> index_t {
  return _array_multiply(std::make_index_sequence<sizeof...(Args)>{}, shape, stride, indices...);
}
} // namespace mytensor

#endif // TENSOR_TENSOR_FUNC_H
