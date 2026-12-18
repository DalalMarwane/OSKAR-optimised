# Install script for directory: /lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/oskar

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

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/oskar/ms/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/oskar/apps/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/oskar/binary/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/oskar/settings/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/oskar/beam_pattern/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/oskar/convert/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/oskar/correlate/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/oskar/gains/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/oskar/harp/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/oskar/imager/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/oskar/interferometer/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/oskar/log/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/oskar/math/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/oskar/mem/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/oskar/sky/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/oskar/telescope/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/oskar/utility/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/oskar/vis/cmake_install.cmake")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "libraries" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liboskar.so.2.12.3" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liboskar.so.2.12.3")
    file(RPATH_CHECK
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liboskar.so.2.12.3"
         RPATH "/lustre/work/pdl17432/udl66be3c/oskar_mpi_gcc14/lib:/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/math_libs/13.2/lib64:/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/cuda/13.2/targets/sbsa-linux/lib")
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE SHARED_LIBRARY FILES "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/oskar/liboskar.so.2.12.3")
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liboskar.so.2.12.3" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liboskar.so.2.12.3")
    file(RPATH_CHANGE
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liboskar.so.2.12.3"
         OLD_RPATH "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/oskar/binary:/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/math_libs/13.2/lib64:/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/cuda/13.2/targets/sbsa-linux/lib:"
         NEW_RPATH "/lustre/work/pdl17432/udl66be3c/oskar_mpi_gcc14/lib:/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/math_libs/13.2/lib64:/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/cuda/13.2/targets/sbsa-linux/lib")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "/usr/bin/strip" "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liboskar.so.2.12.3")
    endif()
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "libraries" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liboskar.so" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liboskar.so")
    file(RPATH_CHECK
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liboskar.so"
         RPATH "/lustre/work/pdl17432/udl66be3c/oskar_mpi_gcc14/lib:/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/math_libs/13.2/lib64:/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/cuda/13.2/targets/sbsa-linux/lib")
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE SHARED_LIBRARY FILES "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/oskar/liboskar.so")
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liboskar.so" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liboskar.so")
    file(RPATH_CHANGE
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liboskar.so"
         OLD_RPATH "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/oskar/binary:/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/math_libs/13.2/lib64:/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/cuda/13.2/targets/sbsa-linux/lib:"
         NEW_RPATH "/lustre/work/pdl17432/udl66be3c/oskar_mpi_gcc14/lib:/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/math_libs/13.2/lib64:/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/cuda/13.2/targets/sbsa-linux/lib")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "/usr/bin/strip" "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liboskar.so")
    endif()
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "headers" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include" TYPE DIRECTORY FILES "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/oskar" FILES_MATCHING REGEX "(oskar.*h$)|(.*hpp$)" REGEX "/build\\_mpi\\_gcc14\\/oskar\\_mpi\\_gcc14\\/include$" EXCLUDE REGEX "/define[^/]*$" EXCLUDE REGEX "/private[^/]*$" EXCLUDE REGEX "/cmake$" EXCLUDE REGEX "/src$" EXCLUDE REGEX "/test$" EXCLUDE REGEX "/tests$" EXCLUDE REGEX "/xml$" EXCLUDE REGEX "/\\.git$" EXCLUDE)
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "headers" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/oskar" TYPE FILE FILES "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/oskar/oskar_version.h")
endif()

