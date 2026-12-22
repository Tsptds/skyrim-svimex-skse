cmake_minimum_required(VERSION 3.25)

project(
        Svimex
        VERSION 1.1.3
        LANGUAGES CXX)
set(PROJECT_LICENSE "GPL-3.0")
set(PROJECT_FRIENDLY_NAME ${PROJECT_NAME})
set(PROJECT_AUTHOR "Tsptds")
set(PROJECT_LONG_NAME "Swimming Extensions")
set(PROJECT_DESCRIPTION ${PROJECT_LONG_NAME})
set(PROJECT_COPYRIGHT "Copyright")

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")
include(GNUInstallDirs)
include(addpluginsources)
include(pluginconfig)
# REX::INI (ModSettings.h) - CommonLibSSE-NG v17+ replaced REX_OPTION_INI with this option
set(COMMONLIB_INI ON CACHE BOOL "Enable REX::INI settings support" FORCE)
include(plugintarget)
include(pluginpackage)
include("${PROJECT_SOURCE_DIR}/local.cmake" OPTIONAL)

######## dependencies
set(Boost_NO_WARN_NEW_VERSIONS 1)
set(Boost_USE_STATIC_LIBS ON)
set(Boost_USE_MULTITHREADED  ON)
find_package(Boost CONFIG REQUIRED COMPONENTS)
if(Boost_FOUND)
    target_link_libraries(${PROJECT_NAME} PRIVATE ${Boost_LIBRARIES})
    target_include_directories(${PROJECT_NAME} PRIVATE ${Boost_INCLUDE_DIRS})
endif()

# find_library(DETOURS_LIBRARY detours REQUIRED)
# target_include_directories(${PROJECT_NAME} PRIVATE ${DETOURS_INCLUDE_DIRS})
# target_link_libraries(${PROJECT_NAME} PRIVATE ${DETOURS_LIBRARY})