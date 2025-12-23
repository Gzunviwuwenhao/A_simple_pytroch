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
