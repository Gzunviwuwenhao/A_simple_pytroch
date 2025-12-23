# umat/CMakeLists.txt

# project name
project(myumat)

# library
add_library(${PROJECT_NAME} STATIC)
find_package(GTest REQUIRED)

#
target_sources(${PROJECT_NAME}
  PRIVATE
  umat.cpp
)

# include dir
target_include_directories(${PROJECT_NAME}
  PUBLIC
  ${ABAQUS_INCLUDE_DIRS}
  ${CMAKE_SOURCE_DIR}/include
  $<BUILD_INTERFACE:${Tensor_Dir}/include>
  $<BUILD_INTERFACE:${Exp_Dir}/include>
  $<BUILD_INTERFACE:${Utils_Dir}/include>
  $<BUILD_INTERFACE:${Umat_Dir}/include>
  # PRIVATE include 目录如果需要再添加
)

# 如果本模块依赖其他库（如第三方库或其他模块），在这里链接它们
target_link_libraries(${PROJECT_NAME}
  PUBLIC
  mytensor
  myutils
)

# 安装头文件
install(
  DIRECTORY include/
  DESTINATION include
  FILES_MATCHING PATTERN "*.h" PATTERN "*.hpp"
)
