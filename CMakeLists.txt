
cmake_minimum_required(VERSION 3.20)

project(TheLastLighthouse LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# --------------------------------------------------
# OpenGL
# --------------------------------------------------
find_package(OpenGL REQUIRED)

# --------------------------------------------------
# GLFW
# --------------------------------------------------
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/extern/glfw/CMakeLists.txt")

    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
    set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)

    add_subdirectory(extern/glfw)

elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/external/glfw/CMakeLists.txt")

    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
    set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)

    add_subdirectory(external/glfw)

else()

    find_package(glfw3 CONFIG QUIET)

endif()

# --------------------------------------------------
# Assimp - GLB / glTF model importer
# --------------------------------------------------
set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ASSIMP_TOOLS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_SAMPLES OFF CACHE BOOL "" FORCE)
set(ASSIMP_INSTALL OFF CACHE BOOL "" FORCE)
set(ASSIMP_WARNINGS_AS_ERRORS OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    assimp
    GIT_REPOSITORY https://github.com/assimp/assimp.git
    GIT_TAG v5.4.3
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(assimp)

# --------------------------------------------------
# GLAD
# --------------------------------------------------
set(GLAD_SOURCE
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/glad/glad.c"
)

if(NOT EXISTS "${GLAD_SOURCE}")
    message(FATAL_ERROR
        "GLAD source not found: ${GLAD_SOURCE}"
    )
endif()

# --------------------------------------------------
# STB Image
# --------------------------------------------------
set(STB_IMAGE_SOURCE
    "${CMAKE_CURRENT_SOURCE_DIR}/src/stb_image.cpp"
)

if(NOT EXISTS "${STB_IMAGE_SOURCE}")
    message(FATAL_ERROR
        "STB implementation file not found: ${STB_IMAGE_SOURCE}"
    )
endif()

# --------------------------------------------------
# Application
# --------------------------------------------------
add_executable(app WIN32
    src/main.cpp
    src/AudioMixer.cpp
    src/stb_image.cpp
    "${GLAD_SOURCE}"
)

# --------------------------------------------------
# Include directories
# --------------------------------------------------
target_include_directories(app PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/glad/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/glm"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/stb"
)

# --------------------------------------------------
# Link libraries
# --------------------------------------------------
if(TARGET glfw)

    target_link_libraries(app PRIVATE glfw)

elseif(TARGET glfw3::glfw)

    target_link_libraries(app PRIVATE glfw3::glfw)

else()

    message(FATAL_ERROR
        "GLFW was not found. Put GLFW source in extern/glfw "
        "or configure an installed glfw3 CMake package."
    )

endif()

target_link_libraries(app PRIVATE
    OpenGL::GL
    assimp
)

if(WIN32)
    target_link_libraries(app PRIVATE winmm)
endif()

# --------------------------------------------------
# Copy project resources beside executable
# --------------------------------------------------
foreach(FOLDER shaders models assets)

    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${FOLDER}")

        add_custom_command(TARGET app POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/${FOLDER}"
            "$<TARGET_FILE_DIR:app>/${FOLDER}"
            COMMENT "Copying ${FOLDER}..."
        )

    endif()

endforeach()

# --------------------------------------------------
# Build information
# --------------------------------------------------
message(STATUS "------------------------------------")
message(STATUS "The Last Lighthouse configuration")
message(STATUS "C++ Standard: C++17")
message(STATUS "Model importer: Assimp")
message(STATUS "Image implementation: STB Image")
message(STATUS "------------------------------------")
