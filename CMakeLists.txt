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


# Find system libuuid via PkgConfig (Ubuntu: apt install uuid-dev)
find_package(PkgConfig REQUIRED)
pkg_check_modules(UUID REQUIRED uuid)

add_executable(talker src/node.cpp)
ament_target_dependencies(talker rclcpp std_msgs)
target_include_directories(talker PRIVATE ${UUID_INCLUDE_DIRS})
target_link_libraries(talker ${UUID_LIBRARIES})

install(TARGETS
  talker
  DESTINATION lib/${PROJECT_NAME})

ament_package()
