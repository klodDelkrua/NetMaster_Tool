cmake_minimum_required(VERSION 3.10)
project(NetMaster_Tool)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(include)

file(GLOB SOURCES "src/*.cpp")

add_executable(NetMaster_Tool ${SOURCES}
        include/IPTool.h
        src/IPTool.cpp
        src/SocketEngine.cpp
        include/SocketEngine.h)
