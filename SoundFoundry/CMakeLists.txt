cmake_minimum_required(VERSION 3.20)
set(SOUNDFOUNDRY_VERSION "0.2.0" CACHE STRING "Plugin version (major.minor.patch)")
set(version_part "(0|[1-9][0-9]?[0-9]?)")
if(NOT SOUNDFOUNDRY_VERSION MATCHES "^${version_part}[.]${version_part}[.]${version_part}$")
    message(FATAL_ERROR "Use a version number like 1.2.3, without a v prefix or leading zeros.")
endif()
project(SoundFoundry VERSION "${SOUNDFOUNDRY_VERSION}" LANGUAGES C CXX)
if(PROJECT_VERSION_MAJOR GREATER 255 OR PROJECT_VERSION_MINOR GREATER 255 OR PROJECT_VERSION_PATCH GREATER 255)
    message(FATAL_ERROR "DPF stores each version component in one byte. Use values from 0 to 255.")
endif()

include(FetchContent)
FetchContent_Declare(dpf
    GIT_REPOSITORY https://github.com/DISTRHO/DPF.git
    GIT_TAG 4238e1c7f0351bbe488d79f0899c540543ac7583
    PATCH_COMMAND "${CMAKE_COMMAND}"
        "-DDPF_SOURCE_DIR=<SOURCE_DIR>"
        "-DPATCH_FILE=${CMAKE_CURRENT_SOURCE_DIR}/patches/dpf-runtime-support.patch"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/ApplyDpfPatch.cmake"
)
FetchContent_MakeAvailable(dpf)

if(MSVC)
    # Populate DPF's header cache before its unchecked Khronos registry downloads.
    file(DOWNLOAD
        "https://raw.githubusercontent.com/KhronosGroup/OpenGL-Registry/6af574a14089ccfee87efe230ebcdd8742859813/api/GL/glext.h"
        "${dpf_SOURCE_DIR}/khronos/GL/glext.h"
        EXPECTED_HASH SHA256=d7b6f15b1bb209e08bd6ada36983f8bb40429e66c24083aa2474d55205d97047
        TLS_VERIFY ON)
    file(DOWNLOAD
        "https://raw.githubusercontent.com/KhronosGroup/EGL-Registry/aa39a34729e6d20b0b982e279c351976a5c91075/api/KHR/khrplatform.h"
        "${dpf_SOURCE_DIR}/khronos/KHR/khrplatform.h"
        EXPECTED_HASH SHA256=7b1e01aaa7ad8f6fc34b5c7bdf79ebf5189bb09e2c4d2e79fc5d350623d11e83
        TLS_VERIFY ON)
endif()

dpf_add_plugin(SoundFoundry
    TARGETS vst3
    FILES_DSP src\\Plugin.cpp
    FILES_UI src\\UI.cpp
)
target_include_directories(SoundFoundry PUBLIC src)
target_compile_features(SoundFoundry PUBLIC cxx_std_17)
target_compile_definitions(SoundFoundry-dsp PRIVATE
    SOUNDFOUNDRY_VERSION_MAJOR=${PROJECT_VERSION_MAJOR}
    SOUNDFOUNDRY_VERSION_MINOR=${PROJECT_VERSION_MINOR}
    SOUNDFOUNDRY_VERSION_PATCH=${PROJECT_VERSION_PATCH})

enable_testing()
add_executable(soundfoundry-test tests\\GainTest.cpp)
target_include_directories(soundfoundry-test PRIVATE src)
target_compile_features(soundfoundry-test PRIVATE cxx_std_17)
add_test(NAME gain COMMAND soundfoundry-test)

add_executable(soundfoundry-processor-test tests\\ProcessorTest.cpp)
target_include_directories(soundfoundry-processor-test PRIVATE src)
target_compile_features(soundfoundry-processor-test PRIVATE cxx_std_17)
add_test(NAME processor COMMAND soundfoundry-processor-test)
