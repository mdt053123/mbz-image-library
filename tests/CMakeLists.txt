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
    image_io_test.cpp
    to_gray_test.cpp
    resize_test.cpp
    convolve_test.cpp
    lazy_view_test.cpp
)
target_link_libraries(mbz_tests PRIVATE mbz::image GTest::gtest_main)

#Register each TEST() with CTest individually
include(GoogleTest)
gtest_discover_tests(mbz_tests)

# each file is built only by its test.
# the test passes if the compiler output contains the expected text.

function(mbz_compile_fail name expected_regex)
    set(src ${CMAKE_CURRENT_SOURCE_DIR}/compile_fail/${name}.cpp)

    # positive control: the same file without the bad line must compile.
    add_executable(cf_ok_${name} ${src})
    target_link_libraries(cf_ok_${name} PRIVATE mbz::image)

    # the real check with the bad line compiled in.
    add_executable(cf_${name} ${src})
    target_link_libraries(cf_${name} PRIVATE mbz::image)
    target_compile_definitions(cf_${name} PRIVATE MBZ_EXPECT_FAIL)
    set_target_properties(cf_${name} PROPERTIES
        EXCLUDE_FROM_ALL TRUE
        EXCLUDE_FROM_DEFAULT_BUILD TRUE)
    
    add_test(NAME compile_fail.${name}
        COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR}
                --target cf_${name} --config $<CONFIG>)
    set_tests_properties(compile_fail.${name} PROPERTIES
        PASS_REGULAR_EXPRESSION "${expected_regex}"
        RESOURCE_LOCK compile_fail)
endfunction()

    mbz_compile_fail(resize_uint32_channel      "float math is for 8 or 16-bit")
    mbz_compile_fail(convolve_padded_pixel      "pixel type cannot have padding")
    mbz_compile_fail(sample_bilinear_int_border     "bilinear_border")
