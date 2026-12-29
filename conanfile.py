from conan import ConanFile
from conan.tools.cmake import CMakeToolchain, CMake, cmake_layout, CMakeDeps


class anon_engineRecipe(ConanFile):
    name = "anon_engine"
    version = "0.1"
    package_type = "static-library"

    license = "Apache-2.0"
    author = "筱樱"
    description = "All in code Engine."

    settings = "os", "compiler", "build_type", "arch"

    requires = (
        "glad/2.0.8",
        "stb/cci.20240531",
        "nlohmann_json/3.12.0",
        "miniaudio/0.11.25",
    )
    default_options = {
        "glad/*:gl_version": "3.3",
        "glad/*:gl_profile": "core",
        "glad/*:no_loader": False,
        "miniaudio/*:header_only": True,
    }

    exports_sources = "CMakeLists.txt", "include/*", "src/*", "shaders/*", "cmake/*"

    def layout(self):
        cmake_layout(self)

    def generate(self):
        deps = CMakeDeps(self)
        deps.generate()
        tc = CMakeToolchain(self)
        tc.generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

    def package(self):
        cmake = CMake(self)
        cmake.install()

    def package_info(self):
        self.cpp_info.libs = ["anon_engine"]
        if self.settings.os == "Linux":
            self.cpp_info.system_libs = ["glfw", "OpenGL"]
