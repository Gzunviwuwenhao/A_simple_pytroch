#include "test_elastic.h"
#include "base_config.h"
#include "elastic.h"
#include "material_config.h"
#include "tensor.h"
#include "gtest/gtest.h"
#include <cmath>
#include <iostream>
#include <ostream>

namespace myumat {
namespace mytest {
TEST_F(test_elastic, stiffness_matrix) {
  using myumat::delta;
  data_t temp[9] = {100.0, 0.0, 0.0, 0.0,  100.0,
                    0.0,   0.0, 0.0, 100.0};
  mytensor::Tensor sigma(static_cast<data_t *>(temp), {3, 3});
  auto T1 = -sigma;
  std::cout << "Input stress tensor: " << sigma << std::endl;
  data_t voidr = 0.6;
  auto stiffness_matrix = myumat::get_stiffness_matrix(sigma, voidr);
  Tensor stiffness = stiffness_matrix;
  myutils::index_t i = 0, j = 0, k = 0, l = 0;
  myutils::index_t size = 3;
  data_t P = sigma.trace() / 3.0;
  data_t G = fmax(G0 * pow((2.973 - voidr), 2.0) / (1.0f + voidr) *
                      sqrt(Pa * P),
                  epsilon);
  data_t Kela = 2.0 * G * (1.0 + nu) / 3.0 / (1.0 - 2.0 * nu);
  for (; i < size; i++) {
    for (; j < size; j++) {
      for (; k < size; k++) {
        for (; l < size; l++) {
          data_t val =
              (Kela - 2.0 / 3.0 * G) * delta(i, j) * delta(k, l) +
              G * (delta(i, k) * delta(j, l) +
                   delta(i, l) * delta(j, k));
          EXPECT_EQ(val, stiffness(i, j, k, l));
        }
      }
    }
  }
}
} // namespace mytest
} // namespace myumat
