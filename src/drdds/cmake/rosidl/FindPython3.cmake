# The ROS generators ask for the same interpreter once per backend.
# Reuse a successful, identical interpreter-only lookup inside this configure.
# Requests for version constraints, headers or libraries always use CMake.
if(Python3_FOUND AND Python3_Interpreter_FOUND AND TARGET Python3::Interpreter
   AND Python3_FIND_COMPONENTS STREQUAL "Interpreter"
   AND NOT Python3_FIND_VERSION AND Python3_EXECUTABLE STREQUAL _drdds_python)
  get_target_property(_interpreter Python3::Interpreter IMPORTED_LOCATION)
  if(_interpreter STREQUAL _drdds_python AND EXISTS "${_interpreter}")
    return()
  endif()
endif()
include("${CMAKE_ROOT}/Modules/FindPython3.cmake")
