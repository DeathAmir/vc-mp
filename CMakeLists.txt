cmake_minimum_required(VERSION 3.20)
project(VCMP01 LANGUAGES C CXX RC)

if(NOT WIN32)
  message(FATAL_ERROR "VC-MP legacy targets are supported by this workflow on Windows.")
endif()

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)
set(CMAKE_MFC_FLAG 1)

add_compile_definitions(_CRT_SECURE_NO_WARNINGS _WINSOCK_DEPRECATED_NO_WARNINGS)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/artifacts")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/artifacts")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/artifacts")

foreach(config Debug Release RelWithDebInfo MinSizeRel)
  string(TOUPPER "${config}" config_upper)
  set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${config_upper} "${CMAKE_BINARY_DIR}/artifacts")
  set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_${config_upper} "${CMAKE_BINARY_DIR}/artifacts")
  set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_${config_upper} "${CMAKE_BINARY_DIR}/artifacts")
endforeach()

if(NOT EXISTS "${CMAKE_SOURCE_DIR}/raknet/PacketEnumerations.h")
  message(FATAL_ERROR "Missing legacy RakNet dependency. Run the dependency preparation step first.")
endif()

file(GLOB RAKNET_SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/raknet/*.cpp")
file(GLOB SERVER_SOURCES CONFIGURE_DEPENDS
  "${CMAKE_SOURCE_DIR}/server/*.cpp"
  "${CMAKE_SOURCE_DIR}/server/gamemode/*.cpp"
)
file(GLOB RCON_SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/rcon/*.cpp")
file(GLOB VCMP_SOURCES CONFIGURE_DEPENDS
  "${CMAKE_SOURCE_DIR}/vcmp/*.cpp"
  "${CMAKE_SOURCE_DIR}/vcmp/game/*.cpp"
  "${CMAKE_SOURCE_DIR}/vcmp/net/*.cpp"
  "${CMAKE_SOURCE_DIR}/vcmp/gamemode/*.cpp"
  "${CMAKE_SOURCE_DIR}/vcmp/d3d8/*.cpp"
  "${CMAKE_SOURCE_DIR}/vcmp/d3dhook/*.cpp"
)

add_executable(vcmp-svr ${SERVER_SOURCES} ${RAKNET_SOURCES} server/svr.rc)
target_include_directories(vcmp-svr PRIVATE
  "${CMAKE_SOURCE_DIR}"
  "${CMAKE_SOURCE_DIR}/server"
  "${CMAKE_SOURCE_DIR}/raknet"
)
target_compile_definitions(vcmp-svr PRIVATE WIN32 _WIN32 _CONSOLE NDEBUG)
target_compile_options(vcmp-svr PRIVATE /W3 /EHsc)
target_link_libraries(vcmp-svr PRIVATE wsock32)

add_executable(rcon ${RCON_SOURCES} ${RAKNET_SOURCES})
target_include_directories(rcon PRIVATE
  "${CMAKE_SOURCE_DIR}"
  "${CMAKE_SOURCE_DIR}/rcon"
  "${CMAKE_SOURCE_DIR}/server"
  "${CMAKE_SOURCE_DIR}/raknet"
)
target_compile_definitions(rcon PRIVATE WIN32 _WIN32 _CONSOLE NDEBUG MAX_PLAYERS=50 MAX_PLAYER_NAME=24)
target_compile_options(rcon PRIVATE /W3 /EHsc)
target_link_libraries(rcon PRIVATE wsock32)

add_library(vcmp MODULE ${VCMP_SOURCES} ${RAKNET_SOURCES} vcmp/exceptbox.rc)
find_package(JPEG REQUIRED)

target_include_directories(vcmp PRIVATE
  "${CMAKE_SOURCE_DIR}"
  "${CMAKE_SOURCE_DIR}/vcmp"
  "${CMAKE_SOURCE_DIR}/vcmp/game"
  "${CMAKE_SOURCE_DIR}/vcmp/net"
  "${CMAKE_SOURCE_DIR}/vcmp/d3d8/include"
  "${CMAKE_SOURCE_DIR}/raknet"
)
target_compile_definitions(vcmp PRIVATE WIN32 _WIN32 _WINDOWS NDEBUG)
target_compile_options(vcmp PRIVATE /W3 /EHsc)
target_link_options(vcmp PRIVATE /SAFESEH:NO /NODEFAULTLIB:LIBC /NODEFAULTLIB:libci)
target_link_directories(vcmp PRIVATE
  "${CMAKE_SOURCE_DIR}/vcmp/d3d8"
)
target_link_libraries(vcmp PRIVATE
  wsock32
  JPEG::JPEG
  d3dx8
  dxguid
  advapi32
  winmm
)
set_target_properties(vcmp PROPERTIES PREFIX "" SUFFIX ".flt")

add_executable(vcmp-launcher WIN32
  launch3/StdAfx.cpp
  launch3/launch3.cpp
  launch3/launch3Dlg.cpp
  launch3/launch3.rc
)
target_include_directories(vcmp-launcher PRIVATE
  "${CMAKE_SOURCE_DIR}/launch3"
)
target_compile_definitions(vcmp-launcher PRIVATE WIN32 _WIN32 _WINDOWS NDEBUG)
target_compile_options(vcmp-launcher PRIVATE /W3 /EHsc)
target_link_libraries(vcmp-launcher PRIVATE
  htmlhelp
  shell32
  advapi32
  comctl32
)
set_target_properties(vcmp-launcher PROPERTIES
  OUTPUT_NAME "vc-mp"
  MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>"
)

message(STATUS "Configured VC-MP Win32 targets: vc-mp.exe, vcmp-svr.exe, rcon.exe, vcmp.flt")
