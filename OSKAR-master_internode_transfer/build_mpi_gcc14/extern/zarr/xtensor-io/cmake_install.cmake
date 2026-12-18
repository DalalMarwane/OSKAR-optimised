# Install script for directory: /lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor-io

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
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/xtensor-io" TYPE FILE FILES
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor-io/include/xtensor-io/xaudio.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor-io/include/xtensor-io/xchunk_store_manager.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor-io/include/xtensor-io/xfile_array.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor-io/include/xtensor-io/xgdal.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor-io/include/xtensor-io/xhighfive.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor-io/include/xtensor-io/ximage.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor-io/include/xtensor-io/xio_binary.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor-io/include/xtensor-io/xio_blosc.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor-io/include/xtensor-io/xio_aws_handler.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor-io/include/xtensor-io/xio_disk_handler.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor-io/include/xtensor-io/xio_gcs_handler.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor-io/include/xtensor-io/xio_gdal_handler.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor-io/include/xtensor-io/xio_gzip.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor-io/include/xtensor-io/xio_zlib.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor-io/include/xtensor-io/xio_file_wrapper.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor-io/include/xtensor-io/xio_vsilfile_wrapper.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor-io/include/xtensor-io/xio_stream_wrapper.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor-io/include/xtensor-io/xnpz.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor-io/include/xtensor-io/xtensor-io.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor-io/include/xtensor-io/xtensor_io_config.hpp"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/xtensor-io/thirdparty" TYPE DIRECTORY FILES "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor-io/include/xtensor-io/thirdparty/zstr")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/cmake/xtensor-io" TYPE FILE FILES
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/extern/zarr/xtensor-io/xtensor-ioConfig.cmake"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/extern/zarr/xtensor-io/xtensor-ioConfigVersion.cmake"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib64/cmake/xtensor-io/xtensor-ioTargets.cmake")
    file(DIFFERENT _cmake_export_file_changed FILES
         "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib64/cmake/xtensor-io/xtensor-ioTargets.cmake"
         "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/extern/zarr/xtensor-io/CMakeFiles/Export/f2c2c59708f2394d343f52aab303fad3/xtensor-ioTargets.cmake")
    if(_cmake_export_file_changed)
      file(GLOB _cmake_old_config_files "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib64/cmake/xtensor-io/xtensor-ioTargets-*.cmake")
      if(_cmake_old_config_files)
        string(REPLACE ";" ", " _cmake_old_config_files_text "${_cmake_old_config_files}")
        message(STATUS "Old export file \"$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib64/cmake/xtensor-io/xtensor-ioTargets.cmake\" will be replaced.  Removing files [${_cmake_old_config_files_text}].")
        unset(_cmake_old_config_files_text)
        file(REMOVE ${_cmake_old_config_files})
      endif()
      unset(_cmake_old_config_files)
    endif()
    unset(_cmake_export_file_changed)
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/cmake/xtensor-io" TYPE FILE FILES "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/extern/zarr/xtensor-io/CMakeFiles/Export/f2c2c59708f2394d343f52aab303fad3/xtensor-ioTargets.cmake")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/pkgconfig" TYPE FILE FILES "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/extern/zarr/xtensor-io/xtensor-io.pc")
endif()

