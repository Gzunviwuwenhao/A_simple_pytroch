# 指定cmake最低版本
cmake_minimum_required(VERSION 3.19)

# 项目信息
project(MyTensor VERSION 1.0.0 LANGUAGES CXX)

# 打印SDK和系统信息
message(STATUS "==========================================")
message(STATUS "Build System Information:")
message(STATUS "  Generator: ${CMAKE_GENERATOR}")
message(STATUS "  Platform: ${CMAKE_SYSTEM_NAME}")
message(STATUS "  System Version: ${CMAKE_SYSTEM_VERSION}")
message(STATUS "  Build Type: ${CMAKE_BUILD_TYPE}")

# 打印Windows SDK信息
if(WIN32)
  message(STATUS "Windows SDK Information:")

  if(DEFINED CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION)
    message(STATUS "  Target Platform Version: ${CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION}")
  else()
    message(STATUS "  Target Platform Version: Not specified")
  endif()

  if(DEFINED CMAKE_VS_WINDOWS_TARGET_PLATFORM)
    message(STATUS "  Target Platform: ${CMAKE_VS_WINDOWS_TARGET_PLATFORM}")
  endif()

  # 检测Visual Studio版本
  if(MSVC)
    message(STATUS "  Visual Studio Version: ${MSVC_VERSION}")
    message(STATUS "  C++ Compiler: ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
    message(STATUS "  Platform Toolset: ${CMAKE_VCTOOLS_VERSION}")
  endif()

  # 检测Windows SDK版本
  if(DEFINED CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION)
    message(STATUS "  Configured SDK Version: ${CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION}")
  endif()

  # 检测实际使用的Windows SDK
  if(DEFINED CMAKE_SYSTEM_VERSION)
    message(STATUS "  System SDK Version: ${CMAKE_SYSTEM_VERSION}")
  endif()
endif()

message(STATUS "==========================================")

# 设置C++标准
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF) # 禁用编译器扩展，如gcc的-std=gnu++17
SET(CMAKE_COLOR_MAKEFILE ON)

# And optionally
SET(CMAKE_VERBOSE_MAKEFILE ON)

# 构建时生成compile_commands.json（重要）
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 添加模块路径
list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")

# 查找第三方库
find_package(ThirdParty REQUIRED)

if(MSVC)
  # 设置Visual Studio特定的编译选项
  add_compile_options(
    "$<$<CONFIG:Release>:/O2>" # 最大优化
    "$<$<CONFIG:Release>:/Ob2>" # 内联扩展
    "$<$<CONFIG:Release>:/GL>" # 全程序优化
    "$<$<CONFIG:Release>:/Gy>" # 函数级链接
    "$<$<CONFIG:RelWithDebInfo>:/Zi>" # 调试信息
    "$<$<CONFIG:Debug>:/Od>" # 禁用优化
    "$<$<CONFIG:Debug>:/RTC1>" # 运行时检查
    "/wd4819" # 禁用C4819编码警告
  )

  # 链接器选项
  add_link_options(
    "$<$<CONFIG:Release>:/LTCG>" # 链接时代码生成
    "$<$<CONFIG:Release>:/OPT:REF>" # 消除未引用函数
    "$<$<CONFIG:Release>:/OPT:ICF>" # 相同COMDAT折叠
  )

  # 特定于Visual Studio 2015的设置
  if(CMAKE_CXX_COMPILER_VERSION VERSION_GREATER_EQUAL 19.0 AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 20.0)
    add_compile_definitions(_MSC_VER=1900) # VS2015的_MSC_VER
  endif()
endif()

# 设置输出目录
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

# 设置安装前缀为项目根目录
set(CMAKE_INSTALL_PREFIX ${CMAKE_SOURCE_DIR})

#[[设置路径
  1. 设置测试可执行文件输出路径
  2. 设置utils 的文件夹路径]]
set(EXECUTABLE_OUTPUT_PATH ${CMAKE_BINARY_DIR}/bin)
set(TEST_OUTPUT_PATH ${CMAKE_BINARY_DIR}/test)
set(Utils_Dir ${CMAKE_SOURCE_DIR}/src/utils)
set(Tensor_Dir ${CMAKE_SOURCE_DIR}/src/tensor)
set(Exp_Dir ${CMAKE_SOURCE_DIR}/src/exp)
set(Umat_Dir ${CMAKE_SOURCE_DIR}/src/umat)

# 添加递归子目录
add_subdirectory(src/app)
add_subdirectory(src/utils)
add_subdirectory(src/tensor)
add_subdirectory(src/exp)

# add_subdirectory(src/umat)

# 只在Debug构建时启用测试
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/tests AND IS_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/tests)
  if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    enable_testing()
    add_subdirectory(tests)
    message(STATUS "Tests enabled (Debug build)")
  else()
    message(STATUS "Tests disabled (not Debug build)")
  endif()
endif()

# 安装目标
# 创建处理头文件的安装目标
find_program(PYTHON_EXECUTABLE python3 python)

if(PYTHON_EXECUTABLE)
  add_custom_target(install_headers
    COMMAND ${PYTHON_EXECUTABLE} ${CMAKE_SOURCE_DIR}/scripts/install_headers.py
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    COMMENT "Processing headers for installation (removing test code)"
  )

  # 安装库文件
  install(TARGETS myutils mytensor myexp
    EXPORT MyTensorTargets
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
  )

  # 安装处理后的头文件
  install(DIRECTORY include/
    DESTINATION include
    FILES_MATCHING PATTERN "*.h" PATTERN "*.hpp"
  )

  # 安装配置文件
  install(EXPORT MyTensorTargets
    FILE MyTensorConfig.cmake
    NAMESPACE MyTensor::
    DESTINATION lib/cmake/MyTensor
  )
else()
  message(WARNING "Python not found, cannot process headers for installation")
endif()
