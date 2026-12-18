# Install script for directory: /lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor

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
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/xtensor" TYPE FILE FILES
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xaccessible.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xaccumulator.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xadapt.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xarray.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xassign.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xaxis_iterator.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xaxis_slice_iterator.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xbroadcast.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xbuffer_adaptor.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xbuilder.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xchunked_array.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xchunked_assign.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xchunked_view.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xcomplex.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xcontainer.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xcsv.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xdynamic_view.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xeval.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xexception.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xexpression.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xexpression_holder.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xexpression_traits.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xfixed.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xfunction.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xfunctor_view.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xgenerator.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xhistogram.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xindex_view.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xinfo.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xio.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xiterable.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xiterator.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xjson.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xlayout.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xmanipulation.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xmasked_view.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xmath.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xmime.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xnoalias.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xnorm.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xnpy.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xoffset_view.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xoperation.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xoptional.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xoptional_assembly.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xoptional_assembly_base.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xoptional_assembly_storage.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xpad.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xrandom.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xreducer.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xrepeat.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xscalar.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xsemantic.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xset_operation.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xshape.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xslice.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xsort.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xstorage.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xstrided_view.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xstrided_view_base.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xstrides.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xtensor.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xtensor_config.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xtensor_forward.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xtensor_simd.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xutils.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xvectorize.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xview.hpp"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/extern/zarr/xtensor/include/xtensor/xview_utils.hpp"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/cmake/xtensor" TYPE FILE FILES
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/extern/zarr/xtensor/xtensorConfig.cmake"
    "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/extern/zarr/xtensor/xtensorConfigVersion.cmake"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib64/cmake/xtensor/xtensorTargets.cmake")
    file(DIFFERENT _cmake_export_file_changed FILES
         "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib64/cmake/xtensor/xtensorTargets.cmake"
         "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/extern/zarr/xtensor/CMakeFiles/Export/479b91f9b9da5825d4c69d349ca89957/xtensorTargets.cmake")
    if(_cmake_export_file_changed)
      file(GLOB _cmake_old_config_files "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib64/cmake/xtensor/xtensorTargets-*.cmake")
      if(_cmake_old_config_files)
        string(REPLACE ";" ", " _cmake_old_config_files_text "${_cmake_old_config_files}")
        message(STATUS "Old export file \"$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib64/cmake/xtensor/xtensorTargets.cmake\" will be replaced.  Removing files [${_cmake_old_config_files_text}].")
        unset(_cmake_old_config_files_text)
        file(REMOVE ${_cmake_old_config_files})
      endif()
      unset(_cmake_old_config_files)
    endif()
    unset(_cmake_export_file_changed)
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/cmake/xtensor" TYPE FILE FILES "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/extern/zarr/xtensor/CMakeFiles/Export/479b91f9b9da5825d4c69d349ca89957/xtensorTargets.cmake")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/pkgconfig" TYPE FILE FILES "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/extern/zarr/xtensor/xtensor.pc")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include" TYPE FILE FILES "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/xtensor.hpp")
endif()

