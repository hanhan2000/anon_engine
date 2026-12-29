cmake_minimum_required(VERSION 3.20)
project(anon_engine VERSION 0.1 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glad REQUIRED)
find_package(stb REQUIRED)
find_package(nlohmann_json REQUIRED)
find_package(miniaudio REQUIRED)

file(GLOB_RECURSE ANON_ENGINE_SOURCES CONFIGURE_DEPENDS src/aengine/*.cpp)

add_library(anon_engine ${ANON_ENGINE_SOURCES})

target_include_directories(anon_engine PUBLIC include)

target_compile_definitions(anon_engine PRIVATE
        GLFW_INCLUDE_NONE
        MA_NO_ENGINE
        MA_NO_RESOURCE_MANAGER
        MA_NO_ENCODING
        MA_NO_GENERATION
)

target_link_libraries(anon_engine PRIVATE
        OpenGL::OpenGL
        glfw
        glad::glad
        stb::stb
        nlohmann_json::nlohmann_json
        miniaudio::miniaudio
)

include(GNUInstallDirs)

install(TARGETS anon_engine
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
