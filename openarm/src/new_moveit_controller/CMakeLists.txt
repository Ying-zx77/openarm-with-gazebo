cmake_minimum_required(VERSION 3.8)
project(new_moveit_controller)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# 查找依赖项
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(moveit_ros_planning_interface REQUIRED)

# 添加可执行文件

add_executable(new_moveit_srdf_control src/new_moveit_srdf_control.cpp)
ament_target_dependencies(new_moveit_srdf_control 
  rclcpp 
  moveit_ros_planning_interface)
# 安装可执行文件
install(TARGETS
  new_moveit_srdf_control
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
