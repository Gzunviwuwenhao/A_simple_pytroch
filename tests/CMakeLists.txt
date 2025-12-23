# tests/utils/CMakeLists.txt
# create project
project(test_main)

# 如果存在测试文件，创建测试可执行文件
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR} AND NOT CMAKE_CONFIGURATION_TYPES)
  # 创建测试可执行文件
  add_executable(${PROJECT_NAME} test_main.cc)

  #
  target_sources(${PROJECT_NAME} PRIVATE

    # tensor/src/test_shape.cc
    # tensor/src/test_storage.cc
    # tensor/src/test_tensor_impl.cc
    # tensor/src/test_tensor.cc
    tensor/src/test_basic_opt.cc

    # tensor/src/test_matrix_op.cc
    # umat/src/test_elastic.cc

    # utils/src/test_array.cc
  )

  # 包含头文件目录
  target_include_directories(${PROJECT_NAME} PRIVATE
    $<$<CONFIG:Debug>:${Tensor_Dir}/include>
    $<$<CONFIG:Debug>:${Utils_Dir}/include>
    $<$<CONFIG:Debug>:${Exp_Dir}/include>
    $<$<CONFIG:Debug>:${CMAKE_SOURCE_DIR}/tests/tensor/include>

    # $<$<CONFIG:Debug>:${CMAKE_SOURCE_DIR}/tests/umat/include>
    $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/third_party/googletest16/googletest/include>
    $<BUILD_INTERFACE:${LIBTORCH_INCLUDE_DIR}>
  )

  # 链接库
  target_link_libraries(${PROJECT_NAME} PRIVATE
    myutils
    mytensor

    # myumat
    gtest
    gtest_main
  )

  # 添加测试
  add_test(NAME ${PROJECT_NAME} COMMAND ${PROJECT_NAME})

  # add_custom_target(check_array
  # COMMAND env CTEST_OUTPUT_ON_FAILURE=1 GTEST_COLOR=1 ${CMAKE_CTEST_COMMAND}
  # DEPENDS ${PROJECT_NAME})
endif()
