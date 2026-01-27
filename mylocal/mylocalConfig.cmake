# mylocalConfig.cmake - CMake config file for libmylocal
#
# Provides the imported target: mylocal::mylocal
#
# Usage:
#   find_package(mylocal REQUIRED)
#   target_link_libraries(your_target mylocal::mylocal)

if(NOT TARGET mylocal::mylocal)
  add_library(mylocal::mylocal SHARED IMPORTED)

  set_target_properties(mylocal::mylocal PROPERTIES
    IMPORTED_LOCATION "/usr/local/lib/libmylocal.so"
    INTERFACE_INCLUDE_DIRECTORIES "/usr/local/include"
  )
endif()

set(mylocal_FOUND TRUE)
set(mylocal_LIBRARIES mylocal::mylocal)
set(mylocal_INCLUDE_DIRS "/usr/local/include")
