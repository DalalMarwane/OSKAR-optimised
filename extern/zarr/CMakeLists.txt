# xtl is header-only.
# We provide the target directly because the system CMake is too old
# for the xtl 0.8.0 CMakeLists.txt.
set(XTL_VERSION_MAJOR 0)
set(XTL_VERSION_MINOR 8)
set(XTL_VERSION_PATCH 0)

add_library(xtl INTERFACE)

target_include_directories(xtl INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/xtl/include>
    $<INSTALL_INTERFACE:include>
)


install(TARGETS xtl EXPORT xtensor-targets)

# Dependency order:
# xtl -> xtensor -> xtensor-io -> zarray -> xtensor-zarr
add_subdirectory(nlohmann_json)
add_subdirectory(xtensor)
add_subdirectory(xtensor-io)
add_subdirectory(zarray)
add_subdirectory(xtensor-zarr)
