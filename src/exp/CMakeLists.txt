# utils/CMakeLists.txt
# project name
project(myexp)

# library
add_library(${PROJECT_NAME} INTERFACE)

#
# target_sources(${PROJECT_NAME}
# PRIVATE

# )
# include dir
target_include_directories(${PROJECT_NAME}
  INTERFACE

  # ${CMAKE_SOURCE_DIR}/include
  $<BUILD_INTERFACE:${Utils_Dir}/include>
  $<BUILD_INTERFACE:${Exp_Dir}/include>
  $<BUILD_INTERFACE:${Exp_Dir}/include/operator>
  $<BUILD_INTERFACE:${Tensor_Dir}/include>

  # PRIVATE include 目录如果需要再添加
)

# 如果本模块依赖其他库（如第三方库或其他模块），在这里链接它们
target_link_libraries(${PROJECT_NAME}
  INTERFACE
  myutils
)

# 安装头文件
install(
  DIRECTORY include/
  DESTINATION include/exp
  FILES_MATCHING PATTERN "*.h" PATTERN "*.hpp"
)

# 为安装版本定义宏以排除测试代码
target_compile_definitions(${PROJECT_NAME}
  INTERFACE
  $<INSTALL_INTERFACE:MYUTILS_BUILD_LIBRARY>
)
