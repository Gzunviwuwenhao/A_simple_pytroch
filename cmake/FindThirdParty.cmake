# FindThirdParty.cmake - 查找 Abaqus、python、Eigen 等开发环境

# 可能的安装路径
set(ABAQUS_POSSIBLE_PATHS
  "E:/ABAQUS2025" # 用户自定义的安装路径 (用户可根据实际安装路径修改)
  "$ENV{ABAQUS_HOME}" # 系统变量的自定义值 key:ABQAUS_HOME value:"E:/ABAQUS2025" (用户需自行设置环境变量)
)

# 查找 Abaqus 根目录
find_path(ABAQUS_ROOT_DIR
  NAMES product # ABAQUS的具体安装路径:ABAQUS_ROOT_DIR ="D:/ABAQUS2024/product"
  PATHS ${ABAQUS_POSSIBLE_PATHS}/product
  DOC "Abaqus installation directory"
  NO_DEFAULT_PATH
)
set(ABAQUS_PRODUCT_DIR
  ${ABAQUS_ROOT_DIR}/product
)
message(STATUS "***********************ThirdParty********************************")

# 查找 ABAQUS 的包含目录和库
if(ABAQUS_PRODUCT_DIR) # ABAQUS 的安装目录
  # message(STATUS "Found Abaqus product directory: ${ABAQUS_PRODUCT_DIR}")
  # CPP编译器code目录
  set(ABAQUS_CXX_CODE_DIR
    ${ABAQUS_PRODUCT_DIR}/win_b64/code
  )

  # message(STATUS "Abaqus C++ code directory: ${ABAQUS_CXX_CODE_DIR}")
  # 包含目录
  set(ABAQUS_INCLUDE_DIRS
    ${ABAQUS_CXX_CODE_DIR}/include
    ${ABAQUS_PRODUCT_DIR}/SMABase/PublicInterfaces
  )

  if(ABAQUS_INCLUDE_DIRS)
    message(STATUS "Found ABAQUS include path: ${ABAQUS_INCLUDE_DIRS}")
  endif()

  # 库目录
  set(ABAQUS_LIBRARY_DIR
    ${ABAQUS_CXX_CODE_DIR}/lib
  )

  # 可执行文件
  set(ABAQUS_BIN_DIR
    ${ABAQUS_CXX_CODE_DIR}/bin
  )

  # 查找必需的库
  find_library(ABAQUS_STANDARDU_LIBRARY
    NAMES standardU
    PATHS ${ABAQUS_LIBRARY_DIR}
    NO_DEFAULT_PATH
  )

  # 设置输出变量
  if(ABAQUS_STANDARDU_LIBRARY)
    set(ABAQUS_LIBRARIES
      ${ABAQUS_STANDARDU_LIBRARY}
    )
    set(Abaqus_FOUND TRUE)
    message(STATUS "Found Abaqus libraries: ${ABAQUS_LIBRARIES}")
  else()
    set(Abaqus_FOUND FALSE)
    message(WARNING "Could not find all required Abaqus libraries")
  endif()
else()
  set(Abaqus_FOUND FALSE)
  message(WARNING "Abaqus not found. Please set ABAQUS_HOME environment variable.")
endif()

#
# 查找 Python
find_program(PYTHON_EXECUTABLE NAMES python3 python)

if(NOT PYTHON_EXECUTABLE)
  message(FATAL_ERROR "Python not found. Please install Python 3.")
else()
  message(STATUS "Found Python Executable: ${PYTHON_EXECUTABLE}")
endif()

# Gtest
# 设置GTEST根目录
set(GTEST_ROOT ${CMAKE_SOURCE_DIR}/third_party/googletest)
set(GTEST_INCLUDE_DIR ${GTEST_ROOT}/googletest/include)

# libtorch
set(LIBTORCH_POSSIBLE_PATHS
  "F:/github/libtorch-win-shared-with-deps-2.9.1+cpu/libtorch" # 当前路径
  "$ENV{LIBTORCH_HOME}" # 环境变量路径
  "C:/libtorch" # 常见安装路径
  "D:/libtorch" # 常见安装路径
)

# 查找 libtorch 根目录
find_path(LIBTORCH_ROOT_DIR
  NAMES include/torch/csrc/api/include/torch/torch.h
  PATHS ${LIBTORCH_POSSIBLE_PATHS}
  DOC "LibTorch installation directory"
  NO_DEFAULT_PATH
)

if(LIBTORCH_ROOT_DIR)
  set(LIBTORCH_PATH ${LIBTORCH_ROOT_DIR})
  set(LIBTORCH_INCLUDE_DIR ${LIBTORCH_PATH}/include)
  set(LIBTORCH_LIBRARY_DIR ${LIBTORCH_PATH}/lib)

  # 查找必需的 libtorch 库
  find_library(LIBTORCH_LIBRARY
    NAMES torch
    PATHS ${LIBTORCH_LIBRARY_DIR}
    NO_DEFAULT_PATH
  )

  find_library(LIBTORCH_C10_LIBRARY
    NAMES c10
    PATHS ${LIBTORCH_LIBRARY_DIR}
    NO_DEFAULT_PATH
  )

  find_library(LIBTORCH_TORCH_CPP_LIBRARY
    NAMES torch_cpu
    PATHS ${LIBTORCH_LIBRARY_DIR}
    NO_DEFAULT_PATH
  )

  # 设置 libtorch 库列表
  if(LIBTORCH_LIBRARY AND LIBTORCH_C10_LIBRARY AND LIBTORCH_TORCH_CPP_LIBRARY)
    set(LIBTORCH_LIBRARIES
      ${LIBTORCH_LIBRARY}
      ${LIBTORCH_C10_LIBRARY}
      ${LIBTORCH_TORCH_CPP_LIBRARY}
    )
    set(LibTorch_FOUND TRUE)
    message(STATUS "Found LibTorch: ${LIBTORCH_PATH}")
    message(STATUS "LibTorch include directory: ${LIBTORCH_INCLUDE_DIR}")
    message(STATUS "LibTorch libraries: ${LIBTORCH_LIBRARIES}")
  else()
    set(LibTorch_FOUND FALSE)
    message(WARNING "Could not find all required LibTorch libraries")
  endif()
else()
  set(LibTorch_FOUND FALSE)
  message(WARNING "LibTorch not found. Please set LIBTORCH_HOME environment variable or update LIBTORCH_POSSIBLE_PATHS.")
endif()

# 使用add_subdirectory直接包含googletest，确保使用项目内构建的库
# 只在Debug构建时启用和安装gtest
if(CMAKE_BUILD_TYPE STREQUAL "Debug" AND EXISTS ${GTEST_ROOT}/CMakeLists.txt)
  # 禁用gtest的安装
  set(gtest_force_shared_crt ON CACHE BOOL "Force shared CRT" FORCE)

  add_subdirectory(${GTEST_ROOT} ${CMAKE_BINARY_DIR}/googletest)
  message(STATUS "Using embedded Google Test from: ${GTEST_ROOT}")

  # 设置gtest目标使用正确的运行时库
  if(MSVC)
    if(TARGET gtest)
      target_compile_options(gtest PRIVATE $<$<CONFIG:Debug>:/MTd> $<$<NOT:$<CONFIG:Debug>>:/MT>)
    endif()

    if(TARGET gtest_main)
      target_compile_options(gtest_main PRIVATE $<$<CONFIG:Debug>:/MTd> $<$<NOT:$<CONFIG:Debug>>:/MT>)
    endif()
  endif()

  # 在Debug构建时安装gtest库
  install(TARGETS gtest gtest_main
    ARCHIVE DESTINATION lib/Debug
    LIBRARY DESTINATION lib/Debug
    RUNTIME DESTINATION bin/Debug
  )
  message(STATUS "Google Test will be installed for Debug build")
elseif(NOT CMAKE_BUILD_TYPE STREQUAL "Debug")
  message(STATUS "Google Test disabled (not Debug build)")
endif()

# 确保所有必需的变量都已找到
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(ThirdParty
  REQUIRED_VARS

  # 有限元路径
  ABAQUS_ROOT_DIR
  ABAQUS_INCLUDE_DIRS
  ABAQUS_LIBRARIES
  ABAQUS_PRODUCT_DIR

  # python 路径
  PYTHON_EXECUTABLE

  # GTEST 路径
  GTEST_INCLUDE_DIR

  # libtorch 路径
  LIBTORCH_INCLUDE_DIR
  LIBTORCH_LIBRARIES
)
message(STATUS "***********************ThirdParty********************************")
