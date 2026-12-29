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

set(ANON_ENGINE_BUILTIN_SHADERS
        "FullscreenVertex|fullscreen.vert"
        "CanvasVertex|canvas.vert"
        "ComponentVertex|component.vert"
        "ComponentFragment|component.frag"
        "ComponentSilhouetteFragment|component_silhouette.frag"
        "CompositeVertex|composite.vert"
        "CompositeFragment|composite.frag"
        "ShadowVertex|3d/shadow.vert"
        "ShadowFragment|3d/shadow.frag"
        "BlurFragment|post/blur.frag"
        "DistortFragment|post/distort.frag"
        "LayerCompositeFragment|post/layer_composite.frag"
        "CopyFragment|post/copy.frag"
        "FxaaFragment|post/aa/fxaa.frag"
)

set(ANON_ENGINE_SHADER_MANIFEST "${CMAKE_CURRENT_BINARY_DIR}/builtin_shaders.manifest")
set(ANON_ENGINE_BUILTIN_SHADER_FILES)
set(ANON_ENGINE_SHADER_MANIFEST_CONTENT "")
foreach(entry IN LISTS ANON_ENGINE_BUILTIN_SHADERS)
  string(REPLACE "|" ";" parts "${entry}")
  list(GET parts 0 shader_id)
  list(GET parts 1 shader_path)
  string(APPEND ANON_ENGINE_SHADER_MANIFEST_CONTENT "${shader_id}|${shader_path}\n")
  list(APPEND ANON_ENGINE_BUILTIN_SHADER_FILES
          "${CMAKE_CURRENT_SOURCE_DIR}/shaders/${shader_path}")
endforeach()
file(WRITE "${ANON_ENGINE_SHADER_MANIFEST}" "${ANON_ENGINE_SHADER_MANIFEST_CONTENT}")

set(ANON_ENGINE_BUILTIN_SHADER_SOURCE
        "${CMAKE_CURRENT_BINARY_DIR}/generated/builtin_shader_sources.cpp")
add_custom_command(
        OUTPUT "${ANON_ENGINE_BUILTIN_SHADER_SOURCE}"
        COMMAND "${CMAKE_COMMAND}"
                "-DSHADER_ROOT=${CMAKE_CURRENT_SOURCE_DIR}/shaders"
                "-DSHADER_MANIFEST=${ANON_ENGINE_SHADER_MANIFEST}"
                "-DOUTPUT=${ANON_ENGINE_BUILTIN_SHADER_SOURCE}"
                -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/embed_builtin_shaders.cmake"
        DEPENDS ${ANON_ENGINE_BUILTIN_SHADER_FILES}
                "${ANON_ENGINE_SHADER_MANIFEST}"
                "${CMAKE_CURRENT_SOURCE_DIR}/cmake/embed_builtin_shaders.cmake"
        VERBATIM
)

add_library(anon_engine ${ANON_ENGINE_SOURCES} "${ANON_ENGINE_BUILTIN_SHADER_SOURCE}")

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
