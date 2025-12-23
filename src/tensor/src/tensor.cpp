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
