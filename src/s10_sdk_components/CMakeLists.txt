cmake_minimum_required(VERSION 3.16)
set(BUILD_PLATFORM "x86" CACHE STRING "Target platform (x86 or arm)")
if(BUILD_PLATFORM STREQUAL "arm" AND NOT DEFINED CMAKE_CXX_COMPILER AND NOT DEFINED CMAKE_TOOLCHAIN_FILE)
  set(CMAKE_CXX_COMPILER "aarch64-linux-gnu-g++")
endif()

project(s10_sdk_components LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

add_definitions(-w)
add_compile_options(-fPIC)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(builtin_interfaces REQUIRED)

find_package(rosidl_generator_cpp REQUIRED)

get_filename_component(sdk "${CMAKE_CURRENT_SOURCE_DIR}/../S10_sdk_deploy" ABSOLUTE)
get_filename_component(schema "${CMAKE_CURRENT_SOURCE_DIR}/../drdds" ABSOLUTE)
set(third_party "${sdk}/third_party")

# Generate just the C++ includes needed by these nodes. Follow nested
# drdds message fields instead of maintaining a duplicate schema.
set(pending JointsDataCmd JointsData ImuData BatteryData Steer)
set(headers "${CMAKE_CURRENT_BINARY_DIR}/include/drdds")
while(pending)
  list(POP_FRONT pending type)
  set(msg "msg/${type}.msg")
  if(msg IN_LIST messages)
    continue()
  endif()
  list(APPEND messages "${msg}")
  list(APPEND inputs "${schema}/${msg}")
  file(STRINGS "${schema}/${msg}" fields REGEX "^[ 	]*(drdds/)?[A-Z][A-Za-z0-9_]*")
  foreach(field IN LISTS fields)
    string(REGEX MATCH "^[ 	]*(drdds/)?([A-Z][A-Za-z0-9_]*)" match "${field}")
    if(EXISTS "${schema}/msg/${CMAKE_MATCH_2}.msg")
      list(APPEND pending "${CMAKE_MATCH_2}")
    endif()
  endforeach()
  string(REGEX REPLACE "(.)([A-Z][a-z]+)" "\\1_\\2" stem "${type}")
  string(REGEX REPLACE "([a-z0-9])([A-Z])" "\\1_\\2" stem "${stem}")
  string(TOLOWER "${stem}" stem)
  list(APPEND generated "${headers}/msg/${stem}.hpp")
  foreach(kind struct traits type_support builder)
    list(APPEND generated "${headers}/msg/detail/${stem}__${kind}.hpp")
  endforeach()
endwhile()
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${inputs})

# Use the same visibility template as drdds. Do not install private headers.
function(s10_visibility_header)
  set(PROJECT_NAME drdds)
  set(PROJECT_NAME_UPPER DRDDS)
  configure_file("${rosidl_generator_cpp_DIR}/../resource/rosidl_generator_cpp__visibility_control.hpp.in"
    "${headers}/msg/rosidl_generator_cpp__visibility_control.hpp" @ONLY)
endfunction()
s10_visibility_header()
file(GLOB templates "${rosidl_generator_cpp_DIR}/../resource/*.em")
get_filename_component(ros_share "${builtin_interfaces_DIR}/../.." ABSOLUTE)
# Respect ROS installations that still use the pre-Python3 CMake variable.
if(PYTHON_EXECUTABLE AND NOT Python3_EXECUTABLE)
  set(Python3_EXECUTABLE "${PYTHON_EXECUTABLE}")
endif()
find_package(Python3 REQUIRED COMPONENTS Interpreter)
set(driver "${CMAKE_CURRENT_SOURCE_DIR}/cmake/generate_headers.py")
add_custom_command(
  OUTPUT "${headers}/.stamp" ${generated}
  COMMAND Python3::Interpreter "${driver}" "${schema}" "${rosidl_generator_cpp_TEMPLATE_DIR}"
    "${headers}" ${messages}
  COMMAND "${CMAKE_COMMAND}" -E touch "${headers}/.stamp"
  DEPENDS ${inputs} ${templates} "${driver}" ${rosidl_generator_cpp_GENERATOR_FILES}
    "${ros_share}/builtin_interfaces/msg/Time.idl"
  WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
  VERBATIM)
add_custom_target(s10_headers DEPENDS "${headers}/.stamp" ${generated})

# Only the two transport adapters require generated messages.
set(transport "${sdk}/interface/robot/s10_factory.cpp"
              "${sdk}/interface/user_command/dds_factory.cpp")
file(GLOB_RECURSE logic CONFIGURE_DEPENDS "${sdk}/state_machine/*.cpp" "${sdk}/interface/user_command/*.cpp")
list(REMOVE_ITEM logic ${transport})
file(GLOB_RECURSE gamepad CONFIGURE_DEPENDS "${third_party}/gamepad/src/*.cpp")
add_library(s10_transport OBJECT ${transport})
add_dependencies(s10_transport s10_headers)
add_library(s10_logic OBJECT "${sdk}/main.cpp" "${sdk}/interface/robot/s10_runtime.cpp" ${logic} ${gamepad})
add_library(${PROJECT_NAME} STATIC $<TARGET_OBJECTS:s10_logic> $<TARGET_OBJECTS:s10_transport>)
foreach(part s10_transport s10_logic)
  target_include_directories(${part} PRIVATE
    "${sdk}/include/types"
    "${sdk}/include/utils"
    "${sdk}/interface/robot"
    "${sdk}/interface/user_command"
    "${sdk}/interface/network"
    "${sdk}/state_machine"
    "${sdk}/run_policy"
    "${third_party}/eigen"
    "${third_party}/gamepad/include"
    "${third_party}/onnxruntime/${BUILD_PLATFORM}/include"
    "${CMAKE_CURRENT_BINARY_DIR}/include")
  ament_target_dependencies(${part} rclcpp std_msgs)
endforeach()

if(CMAKE_VERSION VERSION_GREATER_EQUAL 3.18)
  set_target_properties(s10_logic PROPERTIES UNITY_BUILD ON UNITY_BUILD_MODE GROUP)
  set_source_files_properties(${gamepad} PROPERTIES UNITY_GROUP gamepad)
  set_source_files_properties("${sdk}/main.cpp"
    "${sdk}/state_machine/parameters/s10_control_parameters.cpp"
    "${sdk}/interface/user_command/user_command_interface.cpp" PROPERTIES UNITY_GROUP controller)
endif()

install(TARGETS ${PROJECT_NAME} ARCHIVE DESTINATION lib)
ament_export_libraries(${PROJECT_NAME})
ament_package()
