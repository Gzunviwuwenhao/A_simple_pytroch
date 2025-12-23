# CMake脚本：处理头文件包含路径
function(process_header_includes source_dir dest_dir module_name)
  file(GLOB_RECURSE header_files "${source_dir}/*.h" "${source_dir}/*.hpp")

  foreach(header_file ${header_files})
    # 获取相对路径
    file(RELATIVE_PATH relative_path "${source_dir}" "${header_file}")

    # 设置目标文件路径
    set(dest_file "${dest_dir}/${module_name}/${relative_path}")

    # 读取文件内容
    file(READ "${header_file}" file_content)

    # 替换包含路径
    # 将 #include "filename.h" 替换为 #include "module_name/filename.h"
    string(REGEX REPLACE
      "#include \"([^/\"]+\\.h(pp)?)\""
      "#include \"${module_name}/\\1\""
      processed_content
      "${file_content}"
    )

    # 写入处理后的文件
    get_filename_component(dest_dir_path "${dest_file}" DIRECTORY)
    file(MAKE_DIRECTORY "${dest_dir_path}")
    file(WRITE "${dest_file}" "${processed_content}")
  endforeach()
endfunction()

# 处理各个模块的头文件
message(STATUS "Processing header includes...")
process_header_includes("${CMAKE_SOURCE_DIR}/src/tensor/include" "${CMAKE_SOURCE_DIR}/include" "tensor")
process_header_includes("${CMAKE_SOURCE_DIR}/src/utils/include" "${CMAKE_SOURCE_DIR}/include" "utils")
process_header_includes("${CMAKE_SOURCE_DIR}/src/exp/include" "${CMAKE_SOURCE_DIR}/include" "exp")
message(STATUS "Header includes processing completed!")
