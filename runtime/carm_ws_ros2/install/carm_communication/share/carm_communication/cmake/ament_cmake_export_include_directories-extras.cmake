# generated from ament_cmake_export_include_directories/cmake/ament_cmake_export_include_directories-extras.cmake.in

set(_exported_include_dirs "${carm_communication_DIR}/../../../include;${carm_communication_DIR}/../../../include/carm_poco_net;${carm_communication_DIR}/../../../include/tcp_com;${carm_communication_DIR}/../../../include/local_com;${carm_communication_DIR}/../../../include/shmem_com")

# append include directories to carm_communication_INCLUDE_DIRS
# warn about not existing paths
if(NOT _exported_include_dirs STREQUAL "")
  find_package(ament_cmake_core QUIET REQUIRED)
  foreach(_exported_include_dir ${_exported_include_dirs})
    if(NOT IS_DIRECTORY "${_exported_include_dir}")
      message(WARNING "Package 'carm_communication' exports the include directory '${_exported_include_dir}' which doesn't exist")
    endif()
    normalize_path(_exported_include_dir "${_exported_include_dir}")
    list(APPEND carm_communication_INCLUDE_DIRS "${_exported_include_dir}")
  endforeach()
endif()
