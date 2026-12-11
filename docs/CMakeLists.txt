find_package(Doxygen)
if(NOT DOXYGEN_FOUND)
    message(STATUS "Doxygen not found")
    return()
endif()

set(DOXYGEN_PROJECT_NAME "mbz image library")
set(DOXYGEN_EXTRACT_ALL YES)                   # include members without /** */ comments
set(DOXYGEN_EXCLUDE_PATTERNS "*/stb_*.h")      # skip third-party stb headers
set(DOXYGEN_USE_MDFILE_AS_MAINPAGE "${PROJECT_SOURCE_DIR}/README.md")
set(DOXYGEN_STRIP_FROM_PATH     "${PROJECT_SOURCE_DIR}/library")
set(DOXYGEN_STRIP_FROM_INC_PATH "${PROJECT_SOURCE_DIR}/library")

doxygen_add_docs(docs
    ${PROJECT_SOURCE_DIR}/library
    ${PROJECT_SOURCE_DIR}/README.md
    COMMENT "Generating API documentation with Doxygen"
)