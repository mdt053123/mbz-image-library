set(MBZ_LIBRARY_DIR "${PROJECT_SOURCE_DIR}/library")

#Build the library from io.cpp
add_library(mbz_image
    ${MBZ_LIBRARY_DIR}/io.cpp
    )
add_library(mbz::image ALIAS mbz_image)

find_package(boost_gil CONFIG REQUIRED)
find_package(OpenCV CONFIG REQUIRED)
find_package(PNG REQUIRED)    # only if using GIL png I/O
find_package(JPEG REQUIRED)   # only if using GIL jpeg I/O

target_link_libraries(mbz_image PUBLIC Boost::gil ${OpenCV_LIBS} PNG::PNG JPEG::JPEG)

#Current headers. Update as new headers are added to the library.
target_sources(mbz_image PRIVATE
    ${MBZ_LIBRARY_DIR}/crop.hpp
    ${MBZ_LIBRARY_DIR}/image.hpp
    ${MBZ_LIBRARY_DIR}/image_view.hpp
    ${MBZ_LIBRARY_DIR}/io.hpp
    ${MBZ_LIBRARY_DIR}/pixel.hpp
    ${MBZ_LIBRARY_DIR}/stb_image.h
    ${MBZ_LIBRARY_DIR}/stb_image_write.h
    ${MBZ_LIBRARY_DIR}/filter.hpp
    ${MBZ_LIBRARY_DIR}/resize.hpp
    )

target_include_directories(mbz_image PUBLIC ${MBZ_LIBRARY_DIR})
target_compile_features(mbz_image PUBLIC cxx_std_20)

#Enable warnings; on MSVC, also silence stb's "unsafe C function" warnings
if(MSVC)
    target_compile_options(mbz_image PRIVATE /W4 /permissive- /utf-8)
    target_compile_definitions(mbz_image PRIVATE _CRT_SECURE_NO_WARNINGS)
else()
    target_compile_options(mbz_image PRIVATE -Wall -Wextra -Wpedantic)
endif()

