cmake_minimum_required(VERSION 3.16)
if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
  set(CMAKE_TOOLCHAIN_FILE "$ENV{VITASDK}/share/vita.toolchain.cmake" CACHE PATH "")
endif()
project(pes13probe C)
include("$ENV{VITASDK}/share/vita.cmake" REQUIRED)

set(VITA_MKSFOEX_FLAGS "${VITA_MKSFOEX_FLAGS} -d ATTRIBUTE2=12")

add_executable(pes13probe main.c)
vita_create_self(eboot.bin pes13probe)
vita_create_vpk(pes13probe.vpk PESP00001 eboot.bin
  VERSION 01.00
  NAME "PES13 Probe")
