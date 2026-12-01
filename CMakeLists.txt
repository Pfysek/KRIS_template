cmake_minimum_required(VERSION 3.24)

# ==============================================================================
# PROJECT CONFIGURATION
# Update these when starting a new project
# ==============================================================================
project(PluginTemplate VERSION 0.0.1)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_XCODE_GENERATE_SCHEME OFF)
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# ==============================================================================
# DEPENDENCIES (JUCE, CPM)
# ==============================================================================
set(CPM_DOWNLOAD_VERSION 0.40.1)
set(CPM_DOWNLOAD_LOCATION "${CMAKE_BINARY_DIR}/cmake/CPM_${CPM_DOWNLOAD_VERSION}.cmake")

if (NOT EXISTS ${CPM_DOWNLOAD_LOCATION})
    message(STATUS "Downloading CPM.cmake to ${CPM_DOWNLOAD_LOCATION}")
    file(DOWNLOAD https://github.com/cpm-cmake/CPM.cmake/releases/download/v${CPM_DOWNLOAD_VERSION}/CPM.cmake ${CPM_DOWNLOAD_LOCATION})
endif ()

include(${CPM_DOWNLOAD_LOCATION})

CPMAddPackage(
        NAME juce
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG 9.0.3
)

# ==============================================================================
# SOURCE FILES
# ==============================================================================
set(SourceFiles
        Source/PluginEditor.cpp
        Source/PluginEditor.h
        Source/PluginProcessor.cpp
        Source/PluginProcessor.h
        Source/StyleSheet.cpp
        Source/StyleSheet.h
        Source/MyColors.h
        Source/PresetManager/PresetManagerGUI.cpp
        Source/PresetManager/PresetManagerGUI.h
        Source/PresetManager/PresetManager.cpp
        Source/PresetManager/PresetManager.h
)

# ==============================================================================
# BINARY DATA (Assets)
# ==============================================================================

file(GLOB_RECURSE INTER CONFIGURE_DEPENDS "Source/assets/inter/*")

juce_add_binary_data(BinaryData
        SOURCES
        ${INTER}
        Source/assets/dial.png
        Source/assets/knobBg.png
        Source/assets/background.png
)

# ==============================================================================
# PLUGIN TARGET
# ==============================================================================
juce_add_plugin(${PROJECT_NAME}
        AAX_IDENTIFIER "com.yourcompany.plugintemplate"
        COMPANY_NAME "YourCompany"
        PLUGIN_MANUFACTURER_CODE Templ
        PLUGIN_CODE Tmpl
        FORMATS VST3 AU Standalone AAX
        PRODUCT_NAME "Plugin Template"
        IS_SYNTH FALSE
        NEEDS_MIDI_INPUT FALSE
        NEEDS_MIDI_OUTPUT FALSE
        IS_MIDI_EFFECT FALSE
        EDITOR_WANTS_KEYBOARD_FOCUS FALSE
        COPY_PLUGIN_AFTER_BUILD TRUE
)

target_sources(${PROJECT_NAME} PRIVATE ${SourceFiles})
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${SourceFiles})

target_compile_definitions(${PROJECT_NAME}
        PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(${PROJECT_NAME}
        PUBLIC
        BinaryData
        juce::juce_audio_basics
        juce::juce_audio_devices
        juce::juce_audio_processors
        juce::juce_audio_utils
        juce::juce_core
        juce::juce_data_structures
        juce::juce_dsp
        juce::juce_graphics
        juce::juce_gui_basics
        juce::juce_gui_extra
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

# ==============================================================================
# UNIT TESTING (Catch2)
# ==============================================================================
enable_testing()

CPMAddPackage(
        NAME Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.5.2
)

juce_add_console_app(PluginTests
        PRODUCT_NAME "PluginTests"
)

# Add your test files here
target_sources(PluginTests PRIVATE
        # Tests/YourTest.cpp
)

target_link_libraries(PluginTests PRIVATE
        Catch2::Catch2WithMain
        juce::juce_audio_basics
        juce::juce_core
)

target_include_directories(PluginTests PRIVATE Source)
juce_generate_juce_header(PluginTests)

include(CTest)
list(APPEND CMAKE_MODULE_PATH "${Catch2_SOURCE_DIR}/extras")
include(Catch)
catch_discover_tests(PluginTests)

# ==============================================================================
# BENCHMARKS (Google Benchmark)
# ==============================================================================
set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)

CPMAddPackage(
        NAME benchmark
        GITHUB_REPOSITORY google/benchmark
        VERSION 1.9.4
)

juce_add_console_app(PluginBenchmark
        PRODUCT_NAME "PluginBenchmark"
)

target_sources(PluginBenchmark PRIVATE
        ${SourceFiles}
        # Benchmarks/YourBenchmark.cpp
)

target_compile_definitions(PluginBenchmark
        PRIVATE
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JucePlugin_Name="Plugin Template"
)

target_include_directories(PluginBenchmark PRIVATE Source)

target_link_libraries(PluginBenchmark
        PRIVATE
        BinaryData
        benchmark::benchmark
        juce::juce_audio_basics
        juce::juce_audio_processors
        juce::juce_core
        juce::juce_dsp
        juce::juce_graphics
        juce::juce_gui_basics
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags
)
