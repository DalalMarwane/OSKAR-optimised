set(CMAKE_CUDA_COMPILER "/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/compilers/bin/nvcc")
set(CMAKE_CUDA_HOST_COMPILER "")
set(CMAKE_CUDA_HOST_LINK_LAUNCHER "/cm/local/apps/gcc/14.2.0/bin/g++")
set(CMAKE_CUDA_COMPILER_ID "NVIDIA")
set(CMAKE_CUDA_COMPILER_VERSION "13.2.78")
set(CMAKE_CUDA_DEVICE_LINKER "/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/cuda/13.2/bin/nvlink")
set(CMAKE_CUDA_FATBINARY "/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/cuda/13.2/bin/fatbinary")
set(CMAKE_CUDA_STANDARD_COMPUTED_DEFAULT "17")
set(CMAKE_CUDA_EXTENSIONS_COMPUTED_DEFAULT "ON")
set(CMAKE_CUDA_COMPILE_FEATURES "cuda_std_03;cuda_std_11;cuda_std_14;cuda_std_17;cuda_std_20")
set(CMAKE_CUDA03_COMPILE_FEATURES "cuda_std_03")
set(CMAKE_CUDA11_COMPILE_FEATURES "cuda_std_11")
set(CMAKE_CUDA14_COMPILE_FEATURES "cuda_std_14")
set(CMAKE_CUDA17_COMPILE_FEATURES "cuda_std_17")
set(CMAKE_CUDA20_COMPILE_FEATURES "cuda_std_20")
set(CMAKE_CUDA23_COMPILE_FEATURES "")

set(CMAKE_CUDA_PLATFORM_ID "Linux")
set(CMAKE_CUDA_SIMULATE_ID "GNU")
set(CMAKE_CUDA_COMPILER_FRONTEND_VARIANT "")
set(CMAKE_CUDA_SIMULATE_VERSION "14.2")



set(CMAKE_CUDA_COMPILER_ENV_VAR "CUDACXX")
set(CMAKE_CUDA_HOST_COMPILER_ENV_VAR "CUDAHOSTCXX")

set(CMAKE_CUDA_COMPILER_LOADED 1)
set(CMAKE_CUDA_COMPILER_ID_RUN 1)
set(CMAKE_CUDA_SOURCE_FILE_EXTENSIONS cu)
set(CMAKE_CUDA_LINKER_PREFERENCE 15)
set(CMAKE_CUDA_LINKER_PREFERENCE_PROPAGATES 1)

set(CMAKE_CUDA_SIZEOF_DATA_PTR "8")
set(CMAKE_CUDA_COMPILER_ABI "ELF")
set(CMAKE_CUDA_BYTE_ORDER "LITTLE_ENDIAN")
set(CMAKE_CUDA_LIBRARY_ARCHITECTURE "")

if(CMAKE_CUDA_SIZEOF_DATA_PTR)
  set(CMAKE_SIZEOF_VOID_P "${CMAKE_CUDA_SIZEOF_DATA_PTR}")
endif()

if(CMAKE_CUDA_COMPILER_ABI)
  set(CMAKE_INTERNAL_PLATFORM_ABI "${CMAKE_CUDA_COMPILER_ABI}")
endif()

if(CMAKE_CUDA_LIBRARY_ARCHITECTURE)
  set(CMAKE_LIBRARY_ARCHITECTURE "")
endif()

set(CMAKE_CUDA_COMPILER_TOOLKIT_ROOT "/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/cuda/13.2")
set(CMAKE_CUDA_COMPILER_TOOLKIT_LIBRARY_ROOT "/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/cuda/13.2")
set(CMAKE_CUDA_COMPILER_TOOLKIT_VERSION "13.2.78")
set(CMAKE_CUDA_COMPILER_LIBRARY_ROOT "/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/cuda/13.2")

set(CMAKE_CUDA_ARCHITECTURES_ALL "50-real;52-real;53-real;60-real;61-real;62-real;70-real;72-real;75-real;80-real;86-real;87-real;89-real;90")
set(CMAKE_CUDA_ARCHITECTURES_ALL_MAJOR "50-real;60-real;70-real;80-real;90")
set(CMAKE_CUDA_ARCHITECTURES_NATIVE "100-real")

set(CMAKE_CUDA_TOOLKIT_INCLUDE_DIRECTORIES "/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/cuda/13.2/targets/sbsa-linux/include")

set(CMAKE_CUDA_HOST_IMPLICIT_LINK_LIBRARIES "")
set(CMAKE_CUDA_HOST_IMPLICIT_LINK_DIRECTORIES "/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/cuda/13.2/lib64;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/math_libs/13.2/lib64;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/nccl/lib;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/nvshmem/lib;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/cuda/13.2/targets/sbsa-linux/lib/stubs;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/cuda/13.2/targets/sbsa-linux/lib")
set(CMAKE_CUDA_HOST_IMPLICIT_LINK_FRAMEWORK_DIRECTORIES "")

set(CMAKE_CUDA_IMPLICIT_INCLUDE_DIRECTORIES "/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/hpcx/hpcx-2.50/ompi5/include;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/hpcx/hpcx-2.50/ucc/include;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/hpcx/hpcx-2.50/ucx/include;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/hpcx/hpcx-2.50/sharp/include;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/hpcx/hpcx-2.50/hcoll/include;/cm/local/apps/slurm/current/include;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/cuda/13.2/include;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/math_libs/13.2/include;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/nccl/include;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/nvshmem/include;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/cuda/13.2/targets/sbsa-linux/include/cccl;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/compilers/extras/qd/include/qd;/cm/local/apps/gcc/14.2.0/include/c++/14.2.0;/cm/local/apps/gcc/14.2.0/include/c++/14.2.0/aarch64-unknown-linux-gnu;/cm/local/apps/gcc/14.2.0/include/c++/14.2.0/backward;/cm/local/apps/gcc/14.2.0/lib/gcc/aarch64-unknown-linux-gnu/14.2.0/include;/usr/local/include;/cm/local/apps/gcc/14.2.0/include;/cm/local/apps/gcc/14.2.0/lib/gcc/aarch64-unknown-linux-gnu/14.2.0/include-fixed;/usr/include")
set(CMAKE_CUDA_IMPLICIT_LINK_LIBRARIES "stdc++;m;gcc_s;gcc;c;gcc_s;gcc")
set(CMAKE_CUDA_IMPLICIT_LINK_DIRECTORIES "/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/cuda/13.2/lib64;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/math_libs/13.2/lib64;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/nccl/lib;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/nvshmem/lib;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/cuda/13.2/targets/sbsa-linux/lib/stubs;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/cuda/13.2/targets/sbsa-linux/lib;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/hpcx/hpcx-2.50/hcoll/lib64;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/hpcx/hpcx-2.50/ucc/lib64;/cm/local/apps/slurm/current/lib64;/cm/local/apps/gcc/14.2.0/lib/gcc/aarch64-unknown-linux-gnu/14.2.0;/cm/local/apps/gcc/14.2.0/lib64;/lib64;/usr/lib64;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/hpcx/hpcx-2.50/nccl_spectrum-x_plugin/lib;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/hpcx/hpcx-2.50/nccl_rdma_sharp_plugin/lib;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/hpcx/hpcx-2.50/ompi5/lib;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/hpcx/hpcx-2.50/sharp/lib;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/hpcx/hpcx-2.50/hcoll/lib;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/hpcx/hpcx-2.50/ucc/lib;/cm/shared/opt/nvidia/hpc_sdk/Linux_aarch64/26.5/comm_libs/13.2/hpcx/hpcx-2.50/ucx/lib;/cm/local/apps/slurm/current/lib64/slurm;/cm/local/apps/gcc/14.2.0/lib")
set(CMAKE_CUDA_IMPLICIT_LINK_FRAMEWORK_DIRECTORIES "")

set(CMAKE_CUDA_RUNTIME_LIBRARY_DEFAULT "STATIC")

set(CMAKE_LINKER "/usr/bin/ld")
set(CMAKE_AR "/usr/bin/ar")
set(CMAKE_MT "")
