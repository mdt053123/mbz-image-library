add_executable(mbz_demo
    lazy_test.cpp
)

target_link_libraries(mbz_demo PRIVATE mbz::image)