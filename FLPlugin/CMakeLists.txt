cmake_minimum_required(VERSION 3.15)

project(FLPlugin VERSION 1.0.0)

# Add JUCE
add_subdirectory(JUCE)

# Plugin target
juce_add_plugin(FLPlugin
    COMPANY_NAME "Shahrvand"
    PLUGIN_MANUFACTURER_CODE Manu
    PLUGIN_CODE Phnk
    FORMATS VST3 Standalone
    PRODUCT_NAME "PhonkGenerator"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    VST3_CATEGORIES Instrument Synth
    COPY_PLUGIN_AFTER_BUILD TRUE
)

# Source files
target_sources(FLPlugin
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginProcessor.h
        Source/PluginEditor.cpp
        Source/PluginEditor.h
)

# Compiler definitions
target_compile_definitions(FLPlugin
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

# Link libraries
target_link_libraries(FLPlugin
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
