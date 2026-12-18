set(CMAKE_C_COMPILER "/cm/local/apps/gcc/14.2.0/bin/gcc")
set(CMAKE_C_COMPILER_ARG1 "")
set(CMAKE_C_COMPILER_ID "GNU")
set(CMAKE_C_COMPILER_VERSION "14.2.0")
set(CMAKE_C_COMPILER_VERSION_INTERNAL "")
set(CMAKE_C_COMPILER_WRAPPER "")
set(CMAKE_C_STANDARD_COMPUTED_DEFAULT "17")
set(CMAKE_C_EXTENSIONS_COMPUTED_DEFAULT "ON")
set(CMAKE_C_COMPILE_FEATURES "c_std_90;c_function_prototypes;c_std_99;c_restrict;c_variadic_macros;c_std_11;c_static_assert;c_std_17;c_std_23")
set(CMAKE_C90_COMPILE_FEATURES "c_std_90;c_function_prototypes")
set(CMAKE_C99_COMPILE_FEATURES "c_std_99;c_restrict;c_variadic_macros")
set(CMAKE_C11_COMPILE_FEATURES "c_std_11;c_static_assert")
set(CMAKE_C17_COMPILE_FEATURES "c_std_17")
set(CMAKE_C23_COMPILE_FEATURES "c_std_23")

set(CMAKE_C_PLATFORM_ID "Linux")
set(CMAKE_C_SIMULATE_ID "")
set(CMAKE_C_COMPILER_FRONTEND_VARIANT "GNU")
set(CMAKE_C_SIMULATE_VERSION "")




set(CMAKE_AR "/usr/bin/ar")
set(CMAKE_C_COMPILER_AR "/cm/local/apps/gcc/14.2.0/bin/gcc-ar")
set(CMAKE_RANLIB "/usr/bin/ranlib")
set(CMAKE_C_COMPILER_RANLIB "/cm/local/apps/gcc/14.2.0/bin/gcc-ranlib")
set(CMAKE_LINKER "/usr/bin/ld")
set(CMAKE_MT "")
set(CMAKE_COMPILER_IS_GNUCC 1)
set(CMAKE_C_COMPILER_LOADED 1)
set(CMAKE_C_COMPILER_WORKS TRUE)
set(CMAKE_C_ABI_COMPILED TRUE)

set(CMAKE_C_COMPILER_ENV_VAR "CC")

set(CMAKE_C_COMPILER_ID_RUN 1)
set(CMAKE_C_SOURCE_FILE_EXTENSIONS c;m)
set(CMAKE_C_IGNORE_EXTENSIONS h;H;o;O;obj;OBJ;def;DEF;rc;RC)
set(CMAKE_C_LINKER_PREFERENCE 10)

# Save compiler ABI information.
set(CMAKE_C_SIZEOF_DATA_PTR "8")
set(CMAKE_C_COMPILER_ABI "ELF")
set(CMAKE_C_BYTE_ORDER "LITTLE_ENDIAN")
set(CMAKE_C_LIBRARY_ARCHITECTURE "")

if(CMAKE_C_SIZEOF_DATA_PTR)
  set(CMAKE_SIZEOF_VOID_P "${CMAKE_C_SIZEOF_DATA_PTR}")
endif()

if(CMAKE_C_COMPILER_ABI)
  set(CMAKE_INTERNAL_PLATFORM_ABI "${CMAKE_C_COMPILER_ABI}")
endif()

if(CMAKE_C_LIBRARY_ARCHITECTURE)
  set(CMAKE_LIBRARY_ARCHITECTURE "")
endif()

set(CMAKE_C_CL_SHOWINCLUDES_PREFIX "")
if(CMAKE_C_CL_SHOWINCLUDES_PREFIX)
  set(CMAKE_CL_SHOWINCLUDES_PREFIX "${CMAKE_C_CL_SHOWINCLUDES_PREFIX}")
endif()





set(CMAKE_C_IMPLICIT_INCLUDE_DIRECTORIES "/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/hpcx/hpcx-2.50/ompi5/include;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/hpcx/hpcx-2.50/ucc/include;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/hpcx/hpcx-2.50/ucx/include;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/hpcx/hpcx-2.50/sharp/include;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/hpcx/hpcx-2.50/hcoll/include;/cm/local/apps/slurm/current/include;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/compilers/extras/qd/include/qd;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/nvshmem/include;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/nccl/include;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/math_libs/13.2/include;/cm/local/apps/gcc/14.2.0/lib/gcc/aarch64-unknown-linux-gnu/14.2.0/include;/usr/local/include;/cm/local/apps/gcc/14.2.0/include;/cm/local/apps/gcc/14.2.0/lib/gcc/aarch64-unknown-linux-gnu/14.2.0/include-fixed;/usr/include")
set(CMAKE_C_IMPLICIT_LINK_LIBRARIES "gcc;gcc_s;c;gcc;gcc_s")
set(CMAKE_C_IMPLICIT_LINK_DIRECTORIES "/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/hpcx/hpcx-2.50/hcoll/lib64;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/hpcx/hpcx-2.50/ucc/lib64;/cm/local/apps/slurm/current/lib64;/cm/local/apps/gcc/14.2.0/lib/gcc/aarch64-unknown-linux-gnu/14.2.0;/cm/local/apps/gcc/14.2.0/lib64;/lib64;/usr/lib64;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/hpcx/hpcx-2.50/nccl_spectrum-x_plugin/lib;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/hpcx/hpcx-2.50/nccl_rdma_sharp_plugin/lib;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/hpcx/hpcx-2.50/ompi5/lib;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/hpcx/hpcx-2.50/sharp/lib;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/hpcx/hpcx-2.50/hcoll/lib;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/hpcx/hpcx-2.50/ucc/lib;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/hpcx/hpcx-2.50/ucx/lib;/cm/local/apps/slurm/current/lib64/slurm;/cm/local/apps/gcc/14.2.0/lib")
set(CMAKE_C_IMPLICIT_LINK_FRAMEWORK_DIRECTORIES "")
