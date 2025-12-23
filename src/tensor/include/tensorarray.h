#ifndef TENSOR_TENSORARRAY_H
#define TENSOR_TENSORARRAY_H
#include "exp.hpp"
#include "tensor.h"

namespace mytensor {

class TensorList : public myexp::ExpList<TensorImpl> {
  public:
  // default constructor
  TensorList();
  //
  template <typename ImplType>
  TensorList(myexp::Exp<ImplType> *data, index_t size);
  template <typename ImplType>
  TensorList(const std::initializer_list<ImplType> &list);
};
template <typename ImplType>
TensorList::TensorList(myexp::Exp<ImplType> *data, index_t size)
    : myexp::ExpList<ImplType>(data, size) {}
template <typename ImplType>
TensorList::TensorList(const std::initializer_list<ImplType> &list)
    : myexp::ExpList<ImplType>(list.begin(), list.size) {}
} // namespace mytensor
#endif // TENSOR_TENSORARRAY_H