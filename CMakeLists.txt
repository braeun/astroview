cmake_minimum_required(VERSION 3.13 FATAL_ERROR)

project(astroview VERSION 0.1.0 LANGUAGES CXX)

# Forbid in-tree building
if(CMAKE_SOURCE_DIR MATCHES CMAKE_BINARY_DIR)
      message(STATUS "Please do an out-of-tree build:")
      message(STATUS "rm -f CMakeCache.txt && mkdir build && cd build; cmake .. && make")
      message(FATAL_ERROR "In-tree-build detected!")
endif()

include(CMakeDependentOption)

#-----------------------------------------------------------------------------
# BUILD SYSTEM
#-----------------------------------------------------------------------------

set(CMAKE_VERBOSE_MAKEFILE OFF)

#set(CMAKE_CXX_COMPILER g++)
set(CMAKE_CXX_STANDARD 17)

include(CheckTypeSize)
check_type_size("int" SIZEOF_INT LANGUAGE CXX)
if (${SIZEOF_INT} LESS "4")
  message(FATAL_ERROR "int must be at least 32bit")
endif()

include(GNUInstallDirs)

# enable FetchContent
include(FetchContent)

# keep rpath to actual Qt framework in executable
#set(CMAKE_INSTALL_RPATH_USE_LINK_PATH ON)

#-----------------------------------------------------------------------------
# DEPENDENCIES
#-----------------------------------------------------------------------------

# Specify search path for CMake modules to be loaded by include() and find_package()
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
#set (CMAKE_MODULE_PATH "/usr/local/lib/cmake;/usr/local/lib64/cmake;${CMAKE_MODULE_PATH};${CMAKE_CURRENT_SOURCE_DIR}/cmake")

# load the package to obtain information from pkgconfig
# ensure that packages etc. in /usr/local are found
# do NOT use CMAKE_PREFIX_PATH as it is used by qtcreator to select the Qt version
set(ENV{PKG_CONFIG_PATH} "${PKG_CONFIG_PATH}:/usr/local/lib/pkgconfig:/usr/local/lib64/pkgconfig")
find_package(PkgConfig REQUIRED)

find_package(Qt6 COMPONENTS Widgets Concurrent Network Xml Sql REQUIRED)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6QScintilla)

find_package(astrodb)
if (astrodb_FOUND)
  find_package(astrodb-guiqt)
endif()

pkg_check_modules(EIGEN3 REQUIRED IMPORTED_TARGET eigen3)

# check for CCfits library
pkg_check_modules(CFITSIO IMPORTED_TARGET cfitsio)
if (CFITSIO_FOUND)
  pkg_check_modules(CCFITS IMPORTED_TARGET CCfits)
endif()

# check for optional libjpeg needed for JpegImageWriter and some INDI streams
pkg_check_modules(LIBJPEG IMPORTED_TARGET libjpeg)

# check for libraw
pkg_check_modules(LIBRAW IMPORTED_TARGET libraw)

#check for exif library
pkg_check_modules(EXIV2 IMPORTED_TARGET exiv2)

# logging package
find_package(spdlog)
if (NOT spdlog_FOUND)
  FetchContent_Declare(spdlog                              # name of the content
    GIT_REPOSITORY https://github.com/gabime/spdlog.git    # the repository
    GIT_TAG        v1.17.0                                 # the tag
    )
  FetchContent_MakeAvailable(spdlog)
endif()

#-----------------------------------------------------------------------------
# OPTIONS
#-----------------------------------------------------------------------------
# build options
#-----------------------------------------------------------------------------

#-----------------------------------------------------------------------------
# COMPILE DEFINITIONS
#-----------------------------------------------------------------------------

set(VIEWER_DEF)
list(APPEND VIEWER_DEF -DVIEWER_VERSION_MAJOR=${PROJECT_VERSION_MAJOR})
list(APPEND VIEWER_DEF -DVIEWER_VERSION_MINOR=${PROJECT_VERSION_MINOR})
list(APPEND VIEWER_DEF -DVIEWER_VERSION_PATCH=${PROJECT_VERSION_PATCH})

if (CCFITS_FOUND)
  list(APPEND VIEWER_DEF -DHAVE_CCFITS)
endif()

if (EXIV2_FOUND)
  list(APPEND VIEWER_DEF -DHAVE_EXIV2)
endif()

if (astrodb-guiqt_FOUND)
  list(APPEND VIEWER_DEF -DHAVE_ASTRODB)
endif()

# As moc files are generated in the binary dir, tell CMake
# to always look for includes there:
set(CMAKE_INCLUDE_CURRENT_DIR ON)

#-----------------------------------------------------------------------------
# BUILD ALL COMPONENTS
#-----------------------------------------------------------------------------

add_subdirectory(src)
# add_subdirectory(src/convert)


#-----------------------------------------------------------------------------
# INSTALL
#-----------------------------------------------------------------------------

# keep rpath to actual Qt framework in executable
#set(CMAKE_INSTALL_RPATH_USE_LINK_PATH ON)

