#ifndef OPERATOR_EINSUM_H
#define OPERATOR_EINSUM_H

#include "array.hpp"
#include "base_config.h"
#include "exception.h"
#include "exp_impl.hpp"
#include "shape.h"
#include <vector>

namespace myexp {
namespace opt {

class einsum_impl {
  public:
  struct StateType {
    mytensor::Shape shape_;
    IndexArray contract_dims_;
  };
  template <typename Explist>
  static auto create_state(const Explist &list, std::string equation) -> StateType {
    CHECK_TRUE(!list.empty(), "einsum() : must provide at least one operand");
    // label must be in range [A-Z, a-z]
    constexpr char_t num_of_letters = 'z' - 'a' + 1;
    constexpr char_t total_labels = num_of_letters * 2; // 52 letters
    // Code used to identify ELLIPSIS ("...")
    constexpr char_t ELLIPSIS = total_labels;
    // Convert label in [A-Za-z] to subscript in [0, TOTAL_LABELS)
    auto label_to_subscript = [=](char_t label) -> char_t {
      return std::isupper(label) ? label - 'A' : label - 'a' + num_of_letters;
    };
    // Find arrow (->) to split equation into lhs and rhs
    const auto arrow_pos = equation.find("->");
    const auto lhs = equation.substr(0, arrow_pos);
    // Convert labels for input operands into an index in [0, 52) and store
    // them in op_labels for each operand along with ELLIPSIS if present.
    std::vector<char_t> op_labels;
    bool ell_in_input = false;
    for (index_t i = 0; i < lhs.length(); ++i) {
      const char_t label = lhs[i];
      switch (label) {
      case ' ':
        // Skip spaces
        break;
      case '.':
        CHECK_TRUE(!ell_in_input, "einsum(): found \'.\' for operand ",
                   " for which an ellipsis was already found");
        // Ensure it's a valid ellipsis
        CHECK_TRUE(i + 2 < lhs.length() && lhs[++i] == '.' && lhs[++i] == '.',
                   "einsum(): found \'.\' for operand ", " that is not part of any ellipsis");

        op_labels.push_back(ELLIPSIS);
        ell_in_input = true;
        break;
      default:
        // Parse label
        CHECK_TRUE(std::isalpha(label), "einsum(): invalid subscript given at index ", i,
                   " in the equation string, subscripts must be in [a-z,A-Z]");
        op_labels.push_back(label_to_subscript(label));
      }
    }
    std::vector<index_t> label_count(total_labels, 0);
    index_t ell_num_dim = 0;
  }
};

} // namespace opt
} // namespace myexp
#endif