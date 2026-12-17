cmake_minimum_required(VERSION 3.22.1)
project(ffnative)

option(FF_QNN "Build the Qualcomm QNN/HTP backend" ON)
option(FF_NCNN "Build the ncnn CPU/Vulkan backend" OFF)
set(NCNN_DIR "\${CMAKE_CURRENT_SOURCE_DIR}/../../../../ncnn" CACHE PATH "staged ncnn tree")

set(FFNATIVE_SOURCES ffjni.cpp ffpipe.cpp ffcv.cpp ffnn.cpp ffaudio.cpp ffportrait.cpp)
if(FF_QNN)
    list(APPEND FFNATIVE_SOURCES ffqnn.cpp ffnn_qnn.cpp)
else()
    list(APPEND FFNATIVE_SOURCES ffnn_qnn_stub.cpp)
endif()

add_library(ffnative SHARED \${FFNATIVE_SOURCES})
target_include_directories(ffnative PRIVATE \${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(ffnative android log dl jnigraphics)
target_compile_options(ffnative PRIVATE -O3 -fvisibility=hidden -Wall)

if(NOT FF_QNN)
    target_compile_definitions(ffnative PRIVATE FFNN_NO_QNN)
endif()

if(FF_NCNN)
    if(NOT EXISTS "\${NCNN_DIR}/lib/libncnn.a")
        message(FATAL_ERROR "FF_NCNN=ON but no \${NCNN_DIR}/lib/libncnn.a -- stage the Android ncnn build first")
    endif()
    target_sources(ffnative PRIVATE ffnn_ncnn.cpp)
    target_compile_definitions(ffnative PRIVATE FFNN_HAVE_NCNN)
    target_include_directories(ffnative PRIVATE "\${NCNN_DIR}/include")
    target_link_libraries(ffnative
        "\${NCNN_DIR}/lib/libncnn.a"
        "\${NCNN_DIR}/lib/libglslang.a"
        "\${NCNN_DIR}/lib/libMachineIndependent.a"
        "\${NCNN_DIR}/lib/libGenericCodeGen.a"
        "\${NCNN_DIR}/lib/libOSDependent.a"
        "\${NCNN_DIR}/lib/libSPIRV.a")
    target_link_options(ffnative PRIVATE -fopenmp -static-openmp)
    target_link_libraries(ffnative android)
endif()
