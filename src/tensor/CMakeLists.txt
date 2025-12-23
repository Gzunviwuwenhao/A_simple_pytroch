# utils/CMakeLists.txt
# project name
project(mytensor)

# library
add_library(${PROJECT_NAME} STATIC)

#
target_sources(${PROJECT_NAME}
  PRIVATE
  src/storage.cpp
  src/shape.cpp
  src/tensor.cpp
  src/tensor_impl.cpp
)

# include dir - 根据构建类型选择不同的头文件路径
target_include_directories(${PROJECT_NAME}
  PUBLIC
  # Debug 版本使用 src 目录下的头文件，Release 版本使用 include 目录下的头文件
  $<$<CONFIG:Debug>:${Tensor_Dir}/include>
  $<$<NOT:$<CONFIG:Debug>>:${CMAKE_SOURCE_DIR}/include>
  $<BUILD_INTERFACE:${Utils_Dir}/include>
  $<BUILD_INTERFACE:${Exp_Dir}/include>

  # PRIVATE include 目录如果需要再添加
)

# 如果本模块依赖其他库（如第三方库或其他模块），在这里链接它们
target_link_libraries(${PROJECT_NAME}
  PUBLIC
  myutils
)

# 安装头文件时排除测试相关代码
install(
  DIRECTORY include/
  DESTINATION include/tensor
  FILES_MATCHING PATTERN "*.h" PATTERN "*.hpp"
)

# 为安装版本定义宏以排除测试代码
target_compile_definitions(${PROJECT_NAME}
  PUBLIC
  $<INSTALL_INTERFACE:MYUTILS_BUILD_LIBRARY>
)

# 定义构建类型相关的宏
target_compile_definitions(${PROJECT_NAME}
  PUBLIC
  $<$<CONFIG:Debug>:TENSOR_DEBUG_BUILD=1>
  $<$<CONFIG:Debug>:TENSOR_RELEASE_BUILD=0>
  $<$<NOT:$<CONFIG:Debug>>:TENSOR_DEBUG_BUILD=0>
  $<$<NOT:$<CONFIG:Debug>>:TENSOR_RELEASE_BUILD=1>
)
