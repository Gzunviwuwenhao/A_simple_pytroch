#ifndef TENSOR_DOT_H
#define TENSOR_DOT_H

#include "array.hpp"
#include "base_config.h"
#include "exception.h"
#include "exp_impl.hpp"
#include "shape.h"

#include <algorithm>
#include <cctype>
#include <initializer_list>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <vector>

namespace myexp {
namespace opt {
using namespace myutils;
using myexp::EmptyState;
using myexp::StateTraits;
using mytensor::Shape;
// 操作符标签
struct ContractTag {};
struct BinaryContractTag {};
// 基础操作符特性模板
template <typename Tag>
class BasicDotraits;

// 一元操作符基类
class UnaryDotBase {
  public:
  struct StateType {
    mytensor::Shape shape_;
    IndexArray contract_dims_;
  };
  template <typename Operand>
  static auto create_state(const Operand &operand, std::string equation) -> StateType {
    CHECK_TRUE(!operand.empty(), "einsum() : must provide at least one operand");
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

  private:
};

// 二元操作符基类
template <typename Tag>
class BinaryDotBase {
  public:
  template <typename LI, typename RI, typename... IndexArray>
  auto ndim(const LI &lhs, const RI &rhs, IndexArray... dims) -> index_t {
    index_t lhs_ndim = lhs.ndim();
    index_t rhs_ndim = rhs.ndim();
    index_t pair_num = sizeof...(IndexArray);
    CHECK_TRUE(pair_num <= std::min(lhs_ndim, rhs_ndim), " ");
    index_t result_ndim = lhs_ndim + rhs_ndim - 2 * pair_num;
    return result_ndim > 0 ? result_ndim : 1;
  }
  template <typename LI, typename RI, typename... IndexArray>
  auto size(index_t idx, const LI &lhs, const RI &rhs, IndexArray... dims) -> index_t {
    std::unordered_map<index_t, index_t> used_dims;
    // 验证所有收缩对并填充哈希表
    validate_contraction_pairs(lhs, rhs, used_dims, dims...);
    // 计算结果张量的维度数量
    index_t lhs_ndim = lhs.ndim();
    index_t rhs_ndim = rhs.ndim();
    index_t pair_num = sizeof...(IndexArray);
    index_t res_ndim = lhs_ndim + rhs_ndim - 2 * pair_num;
    if (res_ndim == 0) {
      res_ndim = 1;
    }
    CHECK_IN_RANGE(idx, 0, res_ndim, "Result dimension index %d out of range [0, %d)", idx,
                   res_ndim);

    // 计算左操作数中非收缩维度的数量
    index_t lhs_non_contract_dims = lhs_ndim - pair_num;

    index_t result_idx = 0;

    // 如果结果索引在左操作数的非收缩维度范围内
    if (idx < lhs_non_contract_dims) {
      // 在左操作数的键中寻找原始张量索引
      for (index_t i = 0; i < lhs_ndim; ++i) {
        // 如果当前维度不在收缩维度集合中（即是非收缩维度）
        if (used_dims.find(i) == used_dims.end()) {
          // 当找到对应的结果索引时，返回原始张量在该维度的尺寸
          if (result_idx == idx) {
            return lhs.size(i);
          }
          result_idx++;
        }
      }
    } else {
      // 结果索引在右操作数的非收缩维度范围内
      // 调整结果索引以在右操作数中查找
      index_t rhs_result_idx = idx - lhs_non_contract_dims;
      result_idx = 0;

      // 在右操作数的值中寻找原始张量索引
      for (index_t i = 0; i < rhs_ndim; ++i) {
        // 检查当前维度是否在收缩维度集合的值中
        bool is_contracted = false;
        for (const auto &pair : used_dims) {
          if (pair.second == i) {
            is_contracted = true;
            break;
          }
        }
        // 如果当前维度不是收缩维度
        if (!is_contracted) {
          // 当找到对应的结果索引时，返回原始张量在该维度的尺寸
          if (result_idx == rhs_result_idx) {
            return rhs.size(i);
          }
          result_idx++;
        }
      }
    }

    return 1;
  } // 默认返回1（标量情况）

  private:
  // 递归终止条件 - 所有收缩对已验证
  template <typename LI, typename RI>
  static void validate_contraction_pairs(const LI &lhs, const RI &rhs,
                                         std::unordered_map<index_t, index_t> &used_dims) {
    // 所有收缩对已验证CHECK_IN_RANGE完成
  }
  template <typename LI, typename RI, typename FirstPair, typename... RestPairs>
  static void validate_contraction_pairs(const LI &lhs, const RI &rhs,
                                         std::unordered_map<index_t, index_t> &used_dims,
                                         const FirstPair &first_pair,
                                         const RestPairs &...rest_pairs) {
    // 检查收缩对大小
    CHECK_TRUE(first_pair.size() == 2, "Each contraction pair must have exactly 2 dimensions");
    index_t dim1 = first_pair[0];
    index_t dim2 = first_pair[1];
    // 检查维度是否在有效范围内
    CHECK_IN_RANGE(dim1, 0, lhs.ndim(), "Contraction dimension %d out of range [0, %d)", dim1,
                   lhs.ndim());
    CHECK_IN_RANGE(dim2, 0, rhs.ndim(), "Contraction dimension %d out of range [0, %d)", dim2,
                   rhs.ndim());
    // 检查dim1是否已经被用作键
    auto it1 = used_dims.find(dim1);
    CHECK_TRUE(it1 == used_dims.end(), "Dimension %d is used in Binary contraction pairs", dim1);
    // 检查dim2是否已经被用作值
    for (const auto &pair : used_dims) {
      CHECK_TRUE(pair.second != dim2, "Dimension %d is used in Binary contraction pairs", dim2);
    }
    used_dims[dim1] = dim2;

    validate_contraction_pairs(lhs, rhs, used_dims, rest_pairs...);
  }

}; // class UnaryDotBase

// 一元操作符特性
template <>
class BasicDotraits<ContractTag> {
  public:
  template <typename Operand>
  static auto unary_map(IndexArray &inds, const Operand &operand, IndexArray dims) -> data_t {
    data_t res = 0.0;
    index_t contract_size = operand.size(dims[0]);

    // 构建原始张量的索引数组
    IndexArray dot_inds(operand.ndim());

    for (index_t i = 0; i < contract_size; ++i) {
      index_t result_idx = 0;
      // 填充 dot_inds：对于每个维度，如果是缩并维度则使用
      // i，否则使用结果索引
      for (index_t dim = 0; dim < operand.ndim(); ++dim) {
        if (dim == dims[0] || dim == dims[1]) {
          // 缩并维度使用相同的索引 i
          dot_inds[dim] = i;
        } else {
          // 非缩并维度使用结果索引
          dot_inds[dim] = inds[result_idx];
          result_idx++;
        }
      }
      res += operand.eval(dot_inds);
    }
    return res;
  }
  template <typename Operand>
  static auto unary_map(index_t idx, const Operand &operand, IndexArray dims) -> data_t {
    // 对于标量结果，直接计算缩并值
    if (operand.ndim() == 2) {
      // 2D张量缩并应该产生标量
      data_t res = 0.0;
      index_t contract_size = operand.size(dims[0]);
      for (index_t i = 0; i < contract_size; ++i) {
        IndexArray dot_inds(2);
        dot_inds[dims[0]] = i;
        dot_inds[dims[1]] = i;
        res += operand.eval(dot_inds);
      }
      return res;
    } else {
      // 对于其他情况，使用索引数组版本
      IndexArray inds{idx};
      return unary_map(inds, operand, dims);
    }
  }
};
// 具体操作符定义
class UnaryContract : public UnaryDotBase {};
class BinaryContract : public BinaryDotBase<BinaryContractTag> {};
} // namespace opt
} // namespace myexp
#endif // TENSOR_DOT_H
