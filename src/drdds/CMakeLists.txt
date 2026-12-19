cmake_minimum_required(VERSION 3.5)
project(drdds)

# Default to C99
if(NOT CMAKE_C_STANDARD)
  set(CMAKE_C_STANDARD 99)
endif()

# Default to C++14
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 14)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

if(POLICY CMP0148)
  cmake_policy(SET CMP0148 OLD)
endif()

find_package(ament_cmake REQUIRED)
find_package(rosidl_default_generators REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(std_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)

file(GLOB_RECURSE MSG_FILES CONFIGURE_DEPENDS RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}/msg" "msg/*.msg")
list(TRANSFORM MSG_FILES PREPEND "msg/")

file(GLOB_RECURSE SRV_FILES CONFIGURE_DEPENDS RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}/srv" "srv/*.srv")
list(TRANSFORM SRV_FILES PREPEND "srv/")

# Keep standalone and non-S10 builds on the ordinary ROSIDL path unless
# explicitly requested. The same sources and installed backends are built.
set(drdds_default OFF)
if(BUILD_PLATFORM AND CMAKE_GENERATOR STREQUAL "Unix Makefiles"
    AND "$ENV{ROS_DISTRO}" MATCHES "^(foxy|humble|jazzy)$")
  set(drdds_default ON)
endif()
option(DRDDS_PARALLEL_GENERATION "Overlap ROSIDL backends and group generated sources" ${drdds_default})

if(DRDDS_PARALLEL_GENERATION)
  include(cmake/ParallelInterfaces.cmake)
  drdds_setup()
endif()

rosidl_generate_interfaces(${PROJECT_NAME}
  ${MSG_FILES}
  ${SRV_FILES}
  DEPENDENCIES geometry_msgs std_msgs sensor_msgs
)

if(DRDDS_PARALLEL_GENERATION)
  drdds_finish()
endif()

ament_export_dependencies(rosidl_default_runtime)
ament_package()
