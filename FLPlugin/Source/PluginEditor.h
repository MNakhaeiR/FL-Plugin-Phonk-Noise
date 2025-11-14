#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"

class FLPluginAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    FLPluginAudioProcessorEditor(FLPluginAudioProcessor &);
    ~FLPluginAudioProcessorEditor() override;

    void paint(juce::Graphics &) override;
    void resized() override;

private:
    FLPluginAudioProcessor &audioProcessor;

    // UI Components - Phonk Synth Controls
    juce::Slider subLevelSlider, detuneSlider;
    juce::Slider attackSlider, decaySlider, sustainSlider, releaseSlider;
    juce::Slider distortionSlider, filterSlider, outputGainSlider;
    
    juce::Label subLevelLabel, detuneLabel;
    juce::Label attackLabel, decayLabel, sustainLabel, releaseLabel;
    juce::Label distortionLabel, filterLabel, outputGainLabel;
    
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> subLevelAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> detuneAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attackAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> decayAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> sustainAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> releaseAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> distortionAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> filterAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> outputGainAttachment;    void setupSlider(juce::Slider &slider, juce::Label &label, const juce::String &labelText);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(FLPluginAudioProcessorEditor)
};
