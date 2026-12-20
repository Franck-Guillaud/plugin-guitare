cmake_minimum_required(VERSION 3.22)

project(PluginGuitare VERSION 0.2.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Télécharge le framework JUCE (outil standard pour fabriquer des plugins audio)
include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG        8.0.15
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(PluginGuitare
    COMPANY_NAME            "Franck Guillaud"
    PRODUCT_NAME            "Plugin Guitare"
    BUNDLE_ID               com.franckguillaud.pluginguitare
    PLUGIN_MANUFACTURER_CODE Fgui
    PLUGIN_CODE             Pgt1
    IS_SYNTH                FALSE
    NEEDS_MIDI_INPUT        TRUE   # pour le pédalier Roland FC-300 plus tard
    NEEDS_MIDI_OUTPUT       FALSE
    IS_MIDI_EFFECT          FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    FORMATS                 VST3 Standalone
)

target_sources(PluginGuitare
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
)

target_compile_definitions(PluginGuitare
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_DISPLAY_SPLASH_SCREEN=0
        JUCE_ASIO=1   # pilote ASIO (Windows) pour une latence minimale
)

target_link_libraries(PluginGuitare
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
