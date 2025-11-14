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

    // UI Components - Phonk Controls
    juce::Slider bassPitchSlider, bassDecaySlider, bassDistortionSlider;
    juce::Slider cowbellPitchSlider, cowbellMixSlider;
    juce::Slider noiseAmountSlider, hihatDecaySlider, outputGainSlider;

    juce::Label bassPitchLabel, bassDecayLabel, bassDistortionLabel;
    juce::Label cowbellPitchLabel, cowbellMixLabel;
    juce::Label noiseAmountLabel, hihatDecayLabel, outputGainLabel;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> bassPitchAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> bassDecayAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> bassDistortionAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> cowbellPitchAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> cowbellMixAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> noiseAmountAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> hihatDecayAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> outputGainAttachment;

    void setupSlider(juce::Slider &slider, juce::Label &label, const juce::String &labelText);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(FLPluginAudioProcessorEditor)
};
