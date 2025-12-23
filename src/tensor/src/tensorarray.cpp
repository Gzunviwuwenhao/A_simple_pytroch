#include "tensorarray.h"
#include "base_config.h"
#include "exp.hpp"
#include "shape.h"
#include "tensor.h"
#include "tensor_impl.h"
#include <initializer_list>

namespace mytensor {

TensorList::TensorList() : ExpList<TensorImpl>() {}
} // namespace mytensor