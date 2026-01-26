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


find_path(LOCAL_LIB_INCLUDE_DIR mylocal.h
  # look for mylib.h in the PATHS provided, i.e. hardcoded /usr/local/include,
  # else we look in LOCAL_LIB_DIR, which we set in our pixi.toml
  PATHS /usr/local/include $ENV{LOCAL_LIB_DIR}/include
  NO_DEFAULT_PATH # this is required, stops cmake from looking in ONLY
  # sysroot (conda build environment tells cmake to not look anywhere else) so
  # instead for these specific library overrides we provide the paths explicitly
)

# same as above, we are just looking for the lib, not the header
find_library(LOCAL_LIB_LIBRARY mylocal
  PATHS /usr/local/lib $ENV{LOCAL_LIB_DIR}/lib
  NO_DEFAULT_PATH
)

# Sanity check to make sure we found them
if(NOT LOCAL_LIB_LIBRARY)
  message(FATAL_ERROR "Could not find mylib")
endif()

if(NOT LOCAL_LIB_INCLUDE_DIR)
  message(FATAL_ERROR "Could not find mylib include")
endif()

find_library(LOCAL_LIB_LIBRARY mylocal REQUIRED)
find_path(LOCAL_LIB_INCLUDE_DIR mylocal.h REQUIRED)

add_executable(talker src/node.cpp)
ament_target_dependencies(talker rclcpp std_msgs)
target_include_directories(talker PRIVATE ${LOCAL_LIB_INCLUDE_DIR})
target_link_libraries(talker ${LOCAL_LIB_LIBRARY})

install(TARGETS
  talker
  DESTINATION lib/${PROJECT_NAME})

ament_package()
