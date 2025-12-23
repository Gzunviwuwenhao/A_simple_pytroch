#ifndef UTILS_EXCEPTION_H
#define UTILS_EXCEPTION_H
//
// base_config.h
#include "base_config.h"
#include <cmath>
#include <exception>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>

namespace myutils {
namespace err {

//
class Error : public std::exception {
  public:
  Error(const char *file, const char *func, unsigned int line, const std::string &msg)
      : file_(file), func_(func), line_(line) {
    // Construct the complete error message
    std::ostringstream oss;
    oss << "Error at " << file_ << ":" << line_ << " in function " << func_ << "() - " << msg;
    full_msg_ = oss.str();
  }

  //
  [[nodiscard]] auto what() const noexcept -> const char * override {
    return this->full_msg_.c_str();
  }
  //
  [[nodiscard]] auto file() const noexcept -> const char * { return file_; }
  [[nodiscard]] auto func() const noexcept -> const char * { return func_; }
  [[nodiscard]] auto line() const noexcept -> unsigned int { return line_; }

  private:
  const char *file_;
  const char *func_;
  unsigned int line_;
  std::string full_msg_;
};

// ErrorContext - 专门用于存储错误上下文信息
class ErrorContext {
  public:
  ErrorContext(const char *file, const char *func, unsigned int line,
               std::string prefix = "Validation failed")
      : file_(file), func_(func), line_(line), prefix_(std::move(prefix)) {}
  [[noreturn]] void throw_error(const std::string &msg) const {
    std::ostringstream oss;
    oss << prefix_ << ": " << msg;
    throw Error(file_, func_, line_, oss.str());
  }
  [[nodiscard]] auto file() const noexcept -> const char * { return file_; }
  [[nodiscard]] auto func() const noexcept -> const char * { return func_; }
  [[nodiscard]] auto line() const noexcept -> unsigned int { return line_; }
  [[nodiscard]] auto prefix() const noexcept -> const std::string & { return prefix_; }

  private:
  const char *file_;
  const char *func_;
  unsigned int line_;
  std::string prefix_;
};
// 轻量级验证器基类 - 只包含验证逻辑，不包含错误信息
template <class T>
class BaseValidator {
  public:
  virtual ~BaseValidator() = default;

  // 纯虚函数，子类必须实现验证逻辑
  virtual auto validator(const T &value) const -> bool = 0;
  // 可选的错误消息生成
  virtual auto error_message([[maybe_unused]] const T &value) const -> std::string {
    return "Validation failed";
  }
};
// 条件验证器
class TrueValidator : public BaseValidator<bool> {
  public:
  TrueValidator() = default;
  [[nodiscard]] auto validator(const bool &condition) const -> bool override {
    return static_cast<bool>(condition);
  }
  [[nodiscard]] auto error_message([[maybe_unused]] const bool &condition) const
      -> std::string override {
    return "Condition evaluated to false";
  }
};
// 非空指针验证器
template <class ImplTypePtr>
class NotNullValidator : public BaseValidator<ImplTypePtr *> {
  public:
  auto validator(ImplTypePtr *const &ptr) const -> bool override { return ptr != nullptr; }
  auto error_message([[maybe_unused]] ImplTypePtr *const &ptr) const -> std::string override {
    return "Pointer is null";
  }
};
// 相等验证器
template <typename ImplType>
class EqualValidator : public BaseValidator<ImplType> {
  public:
  explicit EqualValidator(const ImplType &expected)
      : BaseValidator<ImplType>(), expected_(expected) {}
  auto validator(const ImplType &value) const -> bool override { return value == expected_; }
  auto error_message(const ImplType &value) const -> std::string override {
    std::ostringstream oss;
    oss << "Value " << value << " != expected " << expected_;
    return oss.str();
  }

  private:
  ImplType expected_;
};
// 范围验证器
template <typename ImplType>
class RangeValidator : public BaseValidator<ImplType> {
  public:
  RangeValidator(ImplType lower, ImplType upper) : lower_(lower), upper_(upper) {}
  auto validator(const ImplType &value) const -> bool override {
    return value >= lower_ && value < upper_;
  }
  auto error_message(const ImplType &value) const -> std::string override {
    std::ostringstream oss;
    oss << "Value " << value << " out of range [" << lower_ << ", " << upper_ << ")";
    return oss.str();
  }

  private:
  ImplType lower_, upper_;
};
// 浮点数相等验证器
template <typename ImplType>
class FloatEqualValidator : public BaseValidator<ImplType> {
  public:
  FloatEqualValidator(ImplType expected, ImplType tol = static_cast<ImplType>(myutils::epsilon))
      : expected_(expected), tol_(tol) {}
  auto validator(const ImplType &value) const -> bool override {
    return std::abs(value - expected_) <= tol_;
  }
  auto error_message(const ImplType &value) const -> std::string override {
    std::ostringstream oss;
    oss << "Value " << value << " != expected " << expected_ << " (tolerance: " << tol_ << ")";
    return oss.str();
  }

  private:
  ImplType expected_, tol_;
};

// 广播验证器
class BroadcastValidator {
  public:
  template <typename E1, typename E2>
  auto validator(const E1 &e1, const E2 &e2) const -> bool {
    index_t min_dim = std::min(e1.ndim(), e2.ndim());

    for (index_t i = 0; i < min_dim; ++i) {
      if (!(e1.size(i) == e2.size(i) || e1.size(i) == 1 || e2.size(i) == 1)) {
        return false;
      }
    }
    return true;
  }

  template <typename E1, typename E2>
  auto error_message(const E1 &e1, const E2 &e2) const -> std::string {
    index_t min_dim = std::min(e1.ndim(), e2.ndim());

    for (index_t i = 0; i < min_dim; ++i) {
      if (!(e1.size(i) == e2.size(i) || e1.size(i) == 1 || e2.size(i) == 1)) {
        std::ostringstream oss;
        oss << "Size on dimension " << i << " (" << e1.size(i) << " and " << e2.size(i)
            << ") cannot be broadcasted";
        return oss.str();
      }
    }
    return "Broadcast validation failed";
  }
};
// 形状相同验证器
class SameShapeValidator {
  public:
  template <typename E1, typename E2>
  auto validator(const E1 &e1, const E2 &e2) const -> bool {
    if (e1.ndim() != e2.ndim()) {
      return false;
    }

    for (index_t i = 0; i < e1.ndim(); ++i) {
      if (e1.size(i) != e2.size(i)) {
        return false;
      }
    }
    return true;
  }

  template <typename E1, typename E2>
  auto error_message(const E1 &e1, const E2 &e2) const -> std::string {
    if (e1.ndim() != e2.ndim()) {
      std::ostringstream oss;
      oss << "Dimensions mismatch: " << e1.ndim() << "D vs " << e2.ndim() << "D";
      return oss.str();
    }

    for (index_t i = 0; i < e1.ndim(); ++i) {
      if (e1.size(i) != e2.size(i)) {
        std::ostringstream oss;
        oss << "Size on dimension " << i << " mismatch: " << e1.size(i) << " vs " << e2.size(i);
        return oss.str();
      }
    }
    return "Shape validation failed";
  }
};
// 验证器执行器 - 连接验证器和错误上下文
template <typename ValidatorType>
class ValidationExecutor {
  ErrorContext context_;
  ValidatorType validator_;

  public:
  ValidationExecutor(ErrorContext &&context, ValidatorType &&validator)
      : context_(std::move(context)), validator_(std::move(validator)) {}

  template <typename ValueType, typename... Args>
  void operator()(const ValueType &value, const char *format, Args &&...args) const {
    if (!validator_.validator(value)) {
      std::ostringstream oss;
      if (sizeof...(Args) > 0) {
        char buffer[1024];
        std::snprintf(buffer, sizeof(buffer), format, std::forward<Args>(args)...);
        oss << buffer;
      } else {
        oss << format;
      }
      oss << " - " << validator_.error_message(value);
      context_.throw_error(oss.str());
    }
  }
  template <typename ValueType1, typename ValueType2, typename... Args>
  void operator()(const ValueType1 &value1, const ValueType2 &value2, const char *format,
                  Args &&...args) const {
    if (!validator_.validator(value1, value2)) {
      std::ostringstream oss;
      if (sizeof...(Args) > 0) {
        char buffer[1024];
        std::snprintf(buffer, sizeof(buffer), format, std::forward<Args>(args)...);
        oss << buffer;
      } else {
        oss << format;
      }
      oss << " - " << validator_.error_message(value1, value2);
      context_.throw_error(oss.str());
    }
  }
};
// 工厂函数
#define ERROR_LOCATION __FILE__, __func__, __LINE__

inline auto make_error_context(const char *file, const char *func, unsigned int line,
                               const std::string &prefix = "Validation failed") -> ErrorContext {
  return {file, func, line, prefix};
}

// 验证器创建函数
inline auto make_true_validator() -> TrueValidator { return {}; }

template <typename T>
inline auto make_not_null_validator() -> NotNullValidator<T> {
  return {};
}

template <typename T>
inline auto make_equal_validator(const T &expected) {
  return EqualValidator<T>{expected};
}

template <typename T>
inline auto make_range_validator(T lower, T upper) -> RangeValidator<T> {
  return {lower, upper};
}

template <typename T>
inline auto make_float_equal_validator(T expected, T tolerance = static_cast<T>(myutils::epsilon))
    -> FloatEqualValidator<T> {
  return {expected, tolerance};
}

inline auto make_broadcast_validator() -> BroadcastValidator { return {}; }

inline auto make_same_shape_validator() -> SameShapeValidator { return {}; }
// 组合函数：创建验证执行器
template <typename ValidatorFactory, typename... Args>
auto create_validator(ErrorContext &&context, ValidatorFactory &&factory, Args &&...args) {
  auto validator = std::forward<ValidatorFactory>(factory)(std::forward<Args>(args)...);
  return ValidationExecutor<std::decay_t<decltype(validator)>>(std::move(context),
                                                               std::move(validator));
}
} // namespace err

} // namespace myutils
#ifndef CANCEL_CHECK
// 便捷宏用于自动获取文件位置信息
#define CHECK_TRUE(expr, format, ...)                                                              \
  ::myutils::err::create_validator(::myutils::err::make_error_context(ERROR_LOCATION),             \
                                   ::myutils::err::make_true_validator)((expr), (format),          \
                                                                        ##__VA_ARGS__)
#define CHECK_NOT_NULL(ptr, format, ...)                                                           \
  ::myutils::err::create_validator(                                                                \
      ::myutils::err::make_error_context(ERROR_LOCATION),                                          \
      ::myutils::err::make_not_null_validator<std::remove_pointer_t<decltype(ptr)>>)(              \
      (ptr), (format), ##__VA_ARGS__)
#define CHECK_EQUAL(x, y, format, ...)                                                             \
  ::myutils::err::create_validator(::myutils::err::make_error_context(ERROR_LOCATION),             \
                                   ::myutils::err::make_equal_validator<decltype(x)>,              \
                                   (y))((x), (format), ##__VA_ARGS__)

#define CHECK_IN_RANGE(x, lower, upper, format, ...)                                               \
  ::myutils::err::create_validator(::myutils::err::make_error_context(ERROR_LOCATION),             \
                                   ::myutils::err::make_range_validator<decltype(x)>,              \
                                   (lower), (upper))((x), (format), ##__VA_ARGS__)

#define CHECK_FLOAT_EQUAL(x, y, format, ...)                                                       \
  ::myutils::err::create_validator(::myutils::err::make_error_context(ERROR_LOCATION),             \
                                   ::myutils::err::make_float_equal_validator<decltype(x)>,        \
                                   (y))((x), (format), ##__VA_ARGS__)

#define CHECK_EXP_BROADCAST(e1, e2, format, ...)                                                   \
  ::myutils::err::create_validator(::myutils::err::make_error_context(ERROR_LOCATION),             \
                                   ::myutils::err::make_broadcast_validator)((e1), (e2), (format), \
                                                                             ##__VA_ARGS__)

#define CHECK_EXP_SAME_SHAPE(e1, e2, format, ...)                                                  \
  ::myutils::err::create_validator(::myutils::err::make_error_context(ERROR_LOCATION),             \
                                   ::myutils::err::make_same_shape_validator)(                     \
      (e1), (e2), (format), ##__VA_ARGS__)
#endif // CANCEL_CHECK

#endif // UTILS_EXCEPTION_H
