# This file will be configured to contain variables for CPack. These variables
# should be set in the CMake list file of the project before CPack module is
# included. The list of available CPACK_xxx variables and their associated
# documentation may be obtained using
#  cpack --help-variable-list
#
# Some variables are common to all generators (e.g. CPACK_PACKAGE_NAME)
# and some are specific to a generator
# (e.g. CPACK_NSIS_EXTRA_INSTALL_COMMANDS). The generator specific variables
# usually begin with CPACK_<GENNAME>_xxxx.


set(CPACK_BUILD_SOURCE_DIRS "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer;/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14")
set(CPACK_CMAKE_GENERATOR "Unix Makefiles")
set(CPACK_COMPONENT_UNSPECIFIED_HIDDEN "TRUE")
set(CPACK_COMPONENT_UNSPECIFIED_REQUIRED "TRUE")
set(CPACK_DEFAULT_PACKAGE_DESCRIPTION_FILE "/usr/share/cmake/Templates/CPack.GenericDescription.txt")
set(CPACK_DEFAULT_PACKAGE_DESCRIPTION_SUMMARY "OSKAR built using CMake")
set(CPACK_DMG_SLA_USE_RESOURCE_FILE_LICENSE "ON")
set(CPACK_GENERATOR "TGZ")
set(CPACK_INSTALL_CMAKE_PROJECTS "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14;OSKAR;ALL;/")
set(CPACK_INSTALL_PREFIX "/lustre/work/pdl17432/udl66be3c/oskar_mpi_gcc14")
set(CPACK_MODULE_PATH "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/cmake/modules;/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/cmake")
set(CPACK_MONOLITHIC_INSTALL "1")
set(CPACK_NSIS_DISPLAY_NAME "OSKAR 2.12.3-dev")
set(CPACK_NSIS_INSTALLER_ICON_CODE "")
set(CPACK_NSIS_INSTALLER_MUI_ICON_CODE "")
set(CPACK_NSIS_INSTALL_ROOT "$PROGRAMFILES")
set(CPACK_NSIS_PACKAGE_NAME "OSKAR 2.12.3-dev")
set(CPACK_NSIS_UNINSTALL_NAME "Uninstall")
set(CPACK_OBJCOPY_EXECUTABLE "/usr/bin/objcopy")
set(CPACK_OBJDUMP_EXECUTABLE "/usr/bin/objdump")
set(CPACK_OUTPUT_CONFIG_FILE "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/CPackConfig.cmake")
set(CPACK_PACKAGE_DEFAULT_LOCATION "/")
set(CPACK_PACKAGE_DESCRIPTION_FILE "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/README.md")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "OSKAR-2.12.3-dev")
set(CPACK_PACKAGE_FILE_NAME "OSKAR-2.12.3-dev-Linux")
set(CPACK_PACKAGE_INSTALL_DIRECTORY "OSKAR 2.12.3-dev")
set(CPACK_PACKAGE_INSTALL_REGISTRY_KEY "OSKAR 2.12.3-dev")
set(CPACK_PACKAGE_NAME "OSKAR")
set(CPACK_PACKAGE_RELOCATABLE "true")
set(CPACK_PACKAGE_VENDOR "The OSKAR Developers")
set(CPACK_PACKAGE_VERSION "2.12.3-dev")
set(CPACK_PACKAGE_VERSION_MAJOR "2")
set(CPACK_PACKAGE_VERSION_MINOR "12")
set(CPACK_PACKAGE_VERSION_PATCH "3")
set(CPACK_PROJECT_CONFIG_FILE "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/cmake/oskar_cpack.cmake")
set(CPACK_READELF_EXECUTABLE "/usr/bin/readelf")
set(CPACK_RESOURCE_FILE_LICENSE "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/LICENSE")
set(CPACK_RESOURCE_FILE_README "/usr/share/cmake/Templates/CPack.GenericDescription.txt")
set(CPACK_RESOURCE_FILE_WELCOME "/usr/share/cmake/Templates/CPack.GenericWelcome.txt")
set(CPACK_SET_DESTDIR "OFF")
set(CPACK_SOURCE_GENERATOR "ZIP")
set(CPACK_SOURCE_IGNORE_FILES "/build/;/debug/;/dbg/;/release/;;/.git/;/.idea/;/.settings/;;.DS_Store;.project;.cproject;")
set(CPACK_SOURCE_OUTPUT_CONFIG_FILE "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/CPackSourceConfig.cmake")
set(CPACK_SYSTEM_NAME "Linux")
set(CPACK_THREADS "1")
set(CPACK_TOPLEVEL_TAG "Linux")
set(CPACK_WIX_SIZEOF_VOID_P "8")

if(NOT CPACK_PROPERTIES_FILE)
  set(CPACK_PROPERTIES_FILE "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/build_mpi_gcc14/CPackProperties.cmake")
endif()

if(EXISTS ${CPACK_PROPERTIES_FILE})
  include(${CPACK_PROPERTIES_FILE})
endif()
