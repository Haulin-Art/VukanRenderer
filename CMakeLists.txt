cmake_minimum_required(VERSION 3.20)
project(VulkanRenderer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable compile_commands.json for IDE IntelliSense
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# -------------------------------------------------------------------
# Vulkan SDK (found via VULKAN_SDK environment variable)
# -------------------------------------------------------------------
find_package(Vulkan REQUIRED)
message(STATUS "Vulkan SDK: ${Vulkan_INCLUDE_DIRS}")
message(STATUS "Vulkan lib:   ${Vulkan_LIBRARY}")

# -------------------------------------------------------------------
# GLM — header-only math library
# -------------------------------------------------------------------
set(GLM_DIR "${CMAKE_SOURCE_DIR}/dependencies/glm")
add_library(glm INTERFACE)
target_include_directories(glm INTERFACE "${GLM_DIR}")

# -------------------------------------------------------------------
# GLFW — window & input library (DLL import, avoids CRT mismatch)
# -------------------------------------------------------------------
set(GLFW_DIR "${CMAKE_SOURCE_DIR}/dependencies/glfw")
add_library(glfw SHARED IMPORTED)

set_target_properties(glfw PROPERTIES
    IMPORTED_LOCATION "${GLFW_DIR}/lib-vc2022/glfw3.dll"
    IMPORTED_IMPLIB   "${GLFW_DIR}/lib-vc2022/glfw3dll.lib"
    INTERFACE_INCLUDE_DIRECTORIES "${GLFW_DIR}/include"
)

# -------------------------------------------------------------------
# Main executable
# -------------------------------------------------------------------
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.cpp")

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_SOURCE_DIR}/src"
    ${Vulkan_INCLUDE_DIRS}
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Vulkan::Vulkan
    glfw
    glm
)

# -------------------------------------------------------------------
# Copy runtime DLLs next to the executable after build
# -------------------------------------------------------------------
set(RUNTIME_DLLS
    "${GLFW_DIR}/lib-vc2022/glfw3.dll"
)

foreach(DLL ${RUNTIME_DLLS})
    add_custom_command(
        TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${DLL}"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
        COMMENT "Copying runtime DLL: ${DLL}"
    )
endforeach()
