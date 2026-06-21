cmake_minimum_required(VERSION 3.10)

###
set(ProjectName      "ChatTool")
set(CMAKE_BUILD_TYPE "Release")

####
set(CMAKE_DEBUG_POSTFIX d)

# 启用编译命令生成compile_commands.json
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

###
set(3rdparty_DIR ${CMAKE_SOURCE_DIR}/3rdparty)

###
project(${ProjectName} CXX C)

###
include(cmake/cmake.cmake)

#
add_subdirectory(components)
add_subdirectory(samples)
add_subdirectory(apps)
add_subdirectory(tests)

####
#
message("##########################################")
message("** CMAKE_C_COMPILER   : " ${CMAKE_C_COMPILER})
message("** CMAKE_CPP_COMPILER : " ${CMAKE_CXX_COMPILER})
#
message("** CMAKE_C_FLAGS   : " ${CMAKE_C_FLAGS})
message("** CMAKE_CPP_FLAGS : " ${CMAKE_CXX_FLAGS})

message("** COMPILE_COMMANDS_FILE : " ${TARGET_COMPILE_COMMANDS_FILE})