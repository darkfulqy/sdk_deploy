cmake_minimum_required(VERSION 3.16)

set(BUILD_PLATFORM "x86" CACHE STRING "Target platform (x86 or arm)")

if(BUILD_PLATFORM STREQUAL "arm" AND NOT DEFINED CMAKE_CXX_COMPILER AND NOT DEFINED CMAKE_TOOLCHAIN_FILE)
  set(CMAKE_CXX_COMPILER "aarch64-linux-gnu-g++")
endif()

project(s10_sdk_deploy LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 默认构建类型
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()
# 警告忽略和编译选项
add_definitions(-w)
add_compile_options(-fPIC)

# 查找依赖包
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(drdds REQUIRED)

find_package(s10_sdk_components REQUIRED)

set(onnx_lib "${CMAKE_CURRENT_SOURCE_DIR}/third_party/onnxruntime/${BUILD_PLATFORM}/lib")
add_library(onnxruntime SHARED IMPORTED)
set_target_properties(onnxruntime PROPERTIES IMPORTED_LOCATION "${onnx_lib}/libonnxruntime.so")

# Changes to the policy gain table only recompile this small unit and relink.
add_executable(rl_deploy run_policy/s10_gains.cpp)
set_target_properties(rl_deploy PROPERTIES
  BUILD_WITH_INSTALL_RPATH TRUE
  INSTALL_RPATH_USE_LINK_PATH TRUE
  INSTALL_RPATH "${onnx_lib}/;../lib/onnxruntime/")
target_link_options(rl_deploy PRIVATE -Wl,--disable-new-dtags)
target_link_libraries(rl_deploy ${s10_sdk_components_LIBRARIES})
ament_target_dependencies(rl_deploy rclcpp std_msgs drdds)
target_link_libraries(rl_deploy onnxruntime -lpthread -lm -lrt -ldl -lstdc++)

install(TARGETS rl_deploy DESTINATION lib/${PROJECT_NAME})
ament_package()
