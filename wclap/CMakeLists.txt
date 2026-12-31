# RS Broken Media as a WCLAP, see circuit-forge/cmake/circuit-forge.cmake for the two configurations. The original has a Projucer file.
cmake_minimum_required(VERSION 3.25)
project(rsbrokenmedia-wclap VERSION 0.3.1 LANGUAGES C CXX ASM)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CIRCUIT_FORGE "${CMAKE_CURRENT_LIST_DIR}/../../circuit-forge" CACHE PATH "circuit-forge checkout")

set(CIRCUIT_FORGE_JUCE_DEFINITIONS
    JucePlugin_Name="RSBrokenMedia" JucePlugin_Desc="RSBrokenMedia" JucePlugin_Manufacturer="Reilly Spitzfaden"
    JucePlugin_VersionString="${PROJECT_VERSION}" JucePlugin_IsSynth=0 JucePlugin_WantsMidiInput=0
    JucePlugin_ProducesMidiOutput=0 JucePlugin_IsMidiEffect=0 JucePlugin_EditorRequiresKeyboardFocus=0)
include("${CIRCUIT_FORGE}/cmake/circuit-forge-juce.cmake")

set(ROOT "${CMAKE_CURRENT_LIST_DIR}/..")
set(BUNDLE "${CMAKE_BINARY_DIR}/rsbrokenmedia.wclap")
file(GLOB SOURCES CONFIGURE_DEPENDS "${ROOT}/Source/*.cpp" "${ROOT}/Source/gsm/*.c")

if(CIRCUIT_FORGE_VARIANT STREQUAL "editor")
    circuit_forge_binary_data(WEB_FONTS WebFonts "${CIRCUIT_FORGE}/.toolchains/fonts/DejaVuSans.ttf")
    add_executable(rsbrokenmedia_editor editor.cpp ${SOURCES} ${WEB_FONTS})
    set(TARGET rsbrokenmedia_editor)
    circuit_forge_editor(rsbrokenmedia_editor BUNDLE "${BUNDLE}" PAGE "${CMAKE_CURRENT_LIST_DIR}/index.html")
else()
    list(FILTER SOURCES EXCLUDE REGEX "PluginEditor")
    add_executable(rsbrokenmedia_module module.cpp ${SOURCES} "${CIRCUIT_FORGE}/modules/wclap_juce/plugin.cpp")
    target_compile_definitions(rsbrokenmedia_module PRIVATE RSBROKENMEDIA_HEADLESS=1)
    set(TARGET rsbrokenmedia_module)
    circuit_forge_module(rsbrokenmedia_module BUNDLE "${BUNDLE}")
    add_custom_command(TARGET rsbrokenmedia_module POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy "${ROOT}/LICENSE" "${BUNDLE}/LICENSE" VERBATIM)
endif()

target_include_directories(${TARGET} PRIVATE "${ROOT}/Source" "${CMAKE_CURRENT_LIST_DIR}/shim"
    "${CMAKE_CURRENT_BINARY_DIR}/generated")
target_compile_options(${TARGET} PRIVATE -w)
target_link_libraries(${TARGET} PRIVATE circuit_forge_juce)
