include (FetchContent)

#Download GoogleTest at configure time (pinned version)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
#MSVC: use the same runtime library as our code, to avoid linker errors.
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

#Don't install GoogleTest along with our project
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(mbz_tests
    image_test.cpp
    concept_tests.cpp
<<<<<<< HEAD
    image_io_test.cpp
    to_gray_test.cpp
=======
    resize_test.cpp
    convolve_test.cpp
>>>>>>> abad9d1 (Add resize_test.cpp and convolve_test.cpp to CMakeLists.txt on main branch)
)
target_link_libraries(mbz_tests PRIVATE mbz::image GTest::gtest_main)

#Register each TEST() with CTest individually
include(GoogleTest)
gtest_discover_tests(mbz_tests)