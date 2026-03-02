cmake_minimum_required(VERSION 3.8)
project(demo_cpp_pkg)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# 查找依赖包
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
include_directories(include)

# 声明可执行文件
add_executable(cpp_node src/cpp_node.cpp)
add_executable(person_node src/person_node.cpp)
add_executable(learn_auto src/learn_auto.cpp)
add_executable(learn_shared_ptr src/learn_shared_ptr.cpp)
add_executable(learn_lambda src/learn_lambda.cpp)
add_executable(learn_function src/learn_function.cpp)
add_executable(learn_thread src/learn_thread.cpp)

# 为可执行文件链接依赖
ament_target_dependencies(cpp_node rclcpp)
ament_target_dependencies(person_node rclcpp)
ament_target_dependencies(learn_auto rclcpp)
ament_target_dependencies(learn_shared_ptr rclcpp)
ament_target_dependencies(learn_lambda rclcpp)
ament_target_dependencies(learn_function rclcpp)
ament_target_dependencies(learn_thread rclcpp)

# 安装可执行文件
install(TARGETS
  cpp_node
  person_node  
  learn_auto
  learn_shared_ptr
  learn_lambda
  learn_function
  learn_thread
  DESTINATION lib/${PROJECT_NAME}
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  set(ament_cmake_copyright_FOUND TRUE)
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
