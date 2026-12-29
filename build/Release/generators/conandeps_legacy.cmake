message(STATUS "Conan: Using CMakeDeps conandeps_legacy.cmake aggregator via include()")
message(STATUS "Conan: It is recommended to use explicit find_package() per dependency instead")

find_package(glad)
find_package(stb)
find_package(nlohmann_json)
find_package(miniaudio)

set(CONANDEPS_LEGACY  glad::glad  stb::stb  nlohmann_json::nlohmann_json  miniaudio::miniaudio )