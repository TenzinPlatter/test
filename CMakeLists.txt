cmake_minimum_required(VERSION 3.5)
project(pub)

if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 14)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Find ros packages before override so we use conda path
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)

find_package(example_interfaces REQUIRED)

# Find libmylocal via CMake config file
find_package(mylocal REQUIRED)

add_executable(talker src/node.cpp)
ament_target_dependencies(talker rclcpp std_msgs)
target_link_libraries(talker mylocal::mylocal)

install(TARGETS
  talker
  DESTINATION lib/${PROJECT_NAME})

ament_package()
