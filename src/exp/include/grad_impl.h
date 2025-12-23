#ifndef EXP_INCLUDE_GRAD_IMPL_H
#define EXP_INCLUDE_GRAD_IMPL_H

namespace myexp {

template <typename ImplType> class GradImpl {
public:
  const ImplType &self() const { return *static_cast<ImplType *>(this); }
}; // class GradImpl

}; // namespace myexp

#endif // EXP_INCLUDE_GRAD_IMPL_H