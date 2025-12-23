# utils/CMakeLists.txt

# project name
project(myutils)

# library
add_library(${PROJECT_NAME} STATIC)

# Add compile definitions for conditional compilation
target_compile_definitions(${PROJECT_NAME}
  PRIVATE
  $<$<NOT:$<BOOL:${BUILD_TESTING}>>:MYUTILS_BUILD_LIBRARY>
)

#
target_sources(${PROJECT_NAME}
  PRIVATE
  src/allocator.cpp
)

target_include_directories(${PROJECT_NAME} PUBLIC
  $<BUILD_INTERFACE:${Utils_Dir}/include>
)

# 安装头文件（排除test_config.h）
install(
  FILES
    include/allocator.h
    include/array.hpp
    include/base_config.h
    include/exception.h
  DESTINATION include/utils
)

# 如果本模块依赖其他库（如第三方库或其他模块），在这里链接它们
target_link_libraries(${PROJECT_NAME}
  PUBLIC
)
