# src/CMakeLists.txt
# 项目名称
project(main)

# 添加可执行文件
add_executable(${PROJECT_NAME} main.cpp)

# 为可执行文件设置头文件包含路径。
# 因为我们链接的库已经通过PUBLIC包含了它们的路径，所以通常这里不需要额外的include_directories。
# 但如果app自己有私有头文件，可以在这里添加：
# target_include_directories(my_project_app PRIVATE include)

# 最关键的一步：链接我们创建的所有库。
# 这将自动传递所有必要的头文件搜索路径、编译定义和链接库。
target_link_libraries(${PROJECT_NAME}
  PRIVATE
  myutils
)
