# The default Python extension waits for the complete drdds package
# (including linked C++ libraries) to handle interfaces such as actions
# produced at build time. This package has only .msg and .srv files. The
# adapter writes their IDL at configure time. Keep the generator and all
# of its file dependencies, ordering it behind the type descriptions only.
function(drdds_schedule_python)
  set(native "${rosidl_generator_py_DIR}")
  set(template "${native}/custom_command.cmake")
  set(extension "rosidl_generator_py_generate_interfaces.cmake")
  if(NOT EXISTS "${template}" OR NOT EXISTS "${native}/${extension}")
    return()
  endif()
  file(READ "${template}" entry)
  set(original [=[DEPENDS ${target_dependencies} ${rosidl_generate_interfaces_TARGET}]=])
  string(FIND "${entry}" "${original}" pos)
  if(pos EQUAL -1)
    return()
  endif()
  set(replacement [=[DEPENDS ${target_dependencies} ${description_target}]=])
  string(REPLACE "${original}" "${replacement}" entry "${entry}")
  set(stage "${CMAKE_CURRENT_BINARY_DIR}/python-cmake")
  file(MAKE_DIRECTORY "${stage}")
  file(WRITE "${stage}/custom_command.cmake" "${entry}")
  file(WRITE "${stage}/${extension}" [=[
set(description_target)
if(TARGET drdds__rosidl_generator_type_description)
  set(description_target drdds__rosidl_generator_type_description)
endif()
]=] "include([=[${native}/${extension}]=])\n")
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${template}")
  set(rosidl_generator_py_DIR "${stage}" PARENT_SCOPE)
endfunction()
