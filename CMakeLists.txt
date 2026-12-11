cmake_minimum_required(VERSION 3.21)

project(mbz_image_library
    VERSION 0.1.0
    DESCRIPTION "a library for various image types and image manipulation"
    LANGUAGES CXX
    )

#C++20 is required because the library uses <format>.
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

#Allowing VS Code Intellisense/clangd to find the compile flags
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_subdirectory(src)
add_subdirectory(demo)


#Tests are on by default when this is the main project,
#off when another project pulls mbz in as a dependency.
option(MBZ_BUILD_TESTS "Build the unit tests" ${PROJECT_IS_TOP_LEVEL})
if(MBZ_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

add_subdirectory(docs)


#bench 
option(MBZ_BUILD_BENCHMARKS "Build benchmarks (needs OpenCV + Boost.GIL)" OFF)
if(MBZ_BUILD_BENCHMARKS)
    add_subdirectory(benchmarks)
endif()
