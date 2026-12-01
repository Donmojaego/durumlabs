cmake_minimum_required(VERSION 3.22)
project(DURUM_LABS VERSION 0.5.0)

# Windows : runtime C++ intégré (pas besoin d'installer Visual C++ Redistributable)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "")

# JUCE : dossier local (-DJUCE_DIR=...) sinon téléchargé automatiquement
if(DEFINED JUCE_DIR AND EXISTS "${JUCE_DIR}/CMakeLists.txt")
    add_subdirectory(${JUCE_DIR} JUCE)
else()
    include(FetchContent)
    FetchContent_Declare(JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE.git GIT_TAG 8.0.4 GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(JUCE)
endif()

if(CMAKE_CROSSCOMPILING)
    set(DURUM_MANIFEST FALSE)
else()
    set(DURUM_MANIFEST TRUE)
endif()

juce_add_plugin(DurumLabs
    COMPANY_NAME "Room Labs"
    COMPANY_WEBSITE "https://7throomacademy.fr"
    BUNDLE_ID "fr.7throomacademy.durumlabs"
    PLUGIN_MANUFACTURER_CODE Rmlb
    PLUGIN_CODE DrLb
    PRODUCT_NAME "Durum Labs"
    DESCRIPTION "Durum Labs by Room Labs - instrument insolite"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    VST3_CATEGORIES Instrument Synth
    AU_MAIN_TYPE kAudioUnitType_MusicDevice
    COPY_PLUGIN_AFTER_BUILD FALSE
    VST3_AUTO_MANIFEST ${DURUM_MANIFEST}
    ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/installer/icon256.png"
    FORMATS VST3 AU Standalone)

file(GLOB DURUM_ASSETS ${CMAKE_CURRENT_SOURCE_DIR}/assets/or_epice/*.png)
juce_add_binary_data(DurumAssets SOURCES ${DURUM_ASSETS})
file(GLOB DURUM_SAMPLE_FILES ${CMAKE_CURRENT_SOURCE_DIR}/samples/*.ogg)
juce_add_binary_data(DurumSampleData HEADER_NAME DurumSamples.h NAMESPACE DurumSamples SOURCES ${DURUM_SAMPLE_FILES})

target_sources(DurumLabs PRIVATE
    Source/gui/Assets.cpp
    Source/Presets.cpp
    Source/dsp/SampleBank.cpp
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
    Source/dsp/Instruments.cpp
    Source/gui/Panels.cpp
    Source/gui/DurumShell.cpp)

target_include_directories(DurumLabs PRIVATE Source)

# licence Moonbase commune Room Labs (réglages : licensing.json — désactivée tant que le compte n'est pas prêt)
include(${CMAKE_CURRENT_SOURCE_DIR}/common/licensing/RoomLabsLicensing.cmake)
rl_add_licensing(DurumLabs ${CMAKE_CURRENT_SOURCE_DIR}/licensing.json)

target_compile_definitions(DurumLabs PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_DISPLAY_SPLASH_SCREEN=0)

if(MSVC)
    target_compile_options(DurumLabs PRIVATE /utf-8)
endif()

target_link_libraries(DurumLabs
    PRIVATE juce::juce_audio_utils juce::juce_dsp DurumAssets DurumSampleData
    PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_lto_flags juce::juce_recommended_warning_flags)

# Tests hors-ligne (rendu audio de tous les presets + captures du GUI)
option(DURUM_TESTS "Construire l'outil de test" OFF)
if(DURUM_TESTS)
    juce_add_console_app(DurumTests PRODUCT_NAME "DurumTests")
    target_sources(DurumTests PRIVATE tests/TestMain.cpp Source/gui/Assets.cpp Source/Presets.cpp Source/dsp/SampleBank.cpp
        Source/PluginProcessor.cpp Source/PluginEditor.cpp Source/dsp/Instruments.cpp Source/gui/Panels.cpp Source/gui/DurumShell.cpp)
    target_include_directories(DurumTests PRIVATE Source)
    target_compile_definitions(DurumTests PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JucePlugin_Name="Durum Labs" JucePlugin_IsSynth=1)
    rl_add_licensing(DurumTests ${CMAKE_CURRENT_SOURCE_DIR}/licensing.json)
    target_link_libraries(DurumTests PRIVATE juce::juce_audio_utils juce::juce_dsp DurumAssets DurumSampleData PUBLIC juce::juce_recommended_config_flags)
endif()
