cmake_minimum_required(VERSION 3.20)
project(SoundFoundry VERSION 0.1.0 LANGUAGES C CXX)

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

dpf_add_plugin(SoundFoundry
    TARGETS vst3
    FILES_DSP src\\Plugin.cpp
    FILES_UI src\\UI.cpp
)
target_include_directories(SoundFoundry PUBLIC src)
target_compile_features(SoundFoundry PUBLIC cxx_std_17)

enable_testing()
add_executable(soundfoundry-test tests\\GainTest.cpp)
target_include_directories(soundfoundry-test PRIVATE src)
target_compile_features(soundfoundry-test PRIVATE cxx_std_17)
add_test(NAME gain COMMAND soundfoundry-test)

add_executable(soundfoundry-processor-test tests\\ProcessorTest.cpp)
target_include_directories(soundfoundry-processor-test PRIVATE src)
target_compile_features(soundfoundry-processor-test PRIVATE cxx_std_17)
add_test(NAME processor COMMAND soundfoundry-processor-test)
