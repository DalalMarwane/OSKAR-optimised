# Install script for directory: /lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/zarray

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "/lustre/work/pdl17432/udl66be3c/oskar_mpi_gcc14")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "Release")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Install shared libraries without execute permission?
if(NOT DEFINED CMAKE_INSTALL_SO_NO_EXE)
  set(CMAKE_INSTALL_SO_NO_EXE "0")
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "FALSE")
endif()

# Set default install directory permissions.
if(NOT DEFINED CMAKE_OBJDUMP)
  set(CMAKE_OBJDUMP "/usr/bin/objdump")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/zarray" TYPE FILE FILES
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/zarray/include/zarray/zarray.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/zarray/include/zarray/zarray_config.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/zarray/include/zarray/zarray_impl.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/zarray/include/zarray/zarray_wrapper.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/zarray/include/zarray/zassign.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/zarray/include/zarray/zchunked_iterator.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/zarray/include/zarray/zchunked_wrapper.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/zarray/include/zarray/zdispatcher.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/zarray/include/zarray/zdispatching_types.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/zarray/include/zarray/zexpression_wrapper.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/zarray/include/zarray/zfunction.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/zarray/include/zarray/zmath.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/zarray/include/zarray/zscalar_wrapper.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/zarray/include/zarray/zwrappers.hpp"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/cmake/zarray" TYPE FILE FILES
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/extern/zarr/zarray/zarrayConfig.cmake"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/extern/zarr/zarray/zarrayConfigVersion.cmake"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib64/cmake/zarray/zarrayTargets.cmake")
    file(DIFFERENT _cmake_export_file_changed FILES
         "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib64/cmake/zarray/zarrayTargets.cmake"
         "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/extern/zarr/zarray/CMakeFiles/Export/0da05deaeee489dfc804014f26c3401b/zarrayTargets.cmake")
    if(_cmake_export_file_changed)
      file(GLOB _cmake_old_config_files "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib64/cmake/zarray/zarrayTargets-*.cmake")
      if(_cmake_old_config_files)
        string(REPLACE ";" ", " _cmake_old_config_files_text "${_cmake_old_config_files}")
        message(STATUS "Old export file \"$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib64/cmake/zarray/zarrayTargets.cmake\" will be replaced.  Removing files [${_cmake_old_config_files_text}].")
        unset(_cmake_old_config_files_text)
        file(REMOVE ${_cmake_old_config_files})
      endif()
      unset(_cmake_old_config_files)
    endif()
    unset(_cmake_export_file_changed)
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/cmake/zarray" TYPE FILE FILES "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/extern/zarr/zarray/CMakeFiles/Export/0da05deaeee489dfc804014f26c3401b/zarrayTargets.cmake")
endif()

