#include "PluginProcessor.h"
#include "PluginEditor.h"

FLPluginAudioProcessorEditor::FLPluginAudioProcessorEditor(FLPluginAudioProcessor &p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    // Setup 808 Bass controls
    setupSlider(bassPitchSlider, bassPitchLabel, "808 Pitch");
    setupSlider(bassDecaySlider, bassDecayLabel, "Bass Decay");
    setupSlider(bassDistortionSlider, bassDistortionLabel, "Distortion");

    bassPitchAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getValueTreeState(), "bassPitch", bassPitchSlider);
    bassDecayAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getValueTreeState(), "bassDecay", bassDecaySlider);
    bassDistortionAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getValueTreeState(), "bassDistortion", bassDistortionSlider);

    // Setup Cowbell controls
    setupSlider(cowbellPitchSlider, cowbellPitchLabel, "Cowbell Pitch");
    setupSlider(cowbellMixSlider, cowbellMixLabel, "Cowbell Mix");

    cowbellPitchAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getValueTreeState(), "cowbellPitch", cowbellPitchSlider);
    cowbellMixAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getValueTreeState(), "cowbellMix", cowbellMixSlider);

    // Setup Noise/Hi-hat controls
    setupSlider(noiseAmountSlider, noiseAmountLabel, "Noise Amount");
    setupSlider(hihatDecaySlider, hihatDecayLabel, "Hi-Hat Decay");

    noiseAmountAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getValueTreeState(), "noiseAmount", noiseAmountSlider);
    hihatDecayAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getValueTreeState(), "hihatDecay", hihatDecaySlider);

    // Setup Output Gain
    setupSlider(outputGainSlider, outputGainLabel, "Output Gain");

    outputGainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getValueTreeState(), "outputGain", outputGainSlider);

    setSize(700, 450);
}

void FLPluginAudioProcessorEditor::setupSlider(juce::Slider &slider, juce::Label &label, const juce::String &labelText)
{
    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(slider);

    label.setText(labelText, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.attachToComponent(&slider, false);
    addAndMakeVisible(label);
}

FLPluginAudioProcessorEditor::~FLPluginAudioProcessorEditor()
{
}

void FLPluginAudioProcessorEditor::paint(juce::Graphics &g)
{
    // Dark phonk aesthetic
    g.fillAll(juce::Colour(0xff0a0a0a));

    // Title with style
    g.setColour(juce::Colour(0xffff00ff)); // Purple
    g.setFont(juce::Font("Arial", 32.0f, juce::Font::bold));
    g.drawFittedText("PHONK GENERATOR", getLocalBounds().removeFromTop(70),
                     juce::Justification::centred, 1);

    // Section labels
    g.setFont(16.0f);
    g.setColour(juce::Colours::cyan);
    g.drawText("808 BASS", 20, 80, 200, 20, juce::Justification::left);
    g.drawText("COWBELL", 240, 80, 200, 20, juce::Justification::left);
    g.drawText("HI-HAT/NOISE", 460, 80, 200, 20, juce::Justification::left);

    // Dividers
    g.setColour(juce::Colour(0xff333333));
    g.drawLine(230, 100, 230, 350, 2.0f);
    g.drawLine(450, 100, 450, 350, 2.0f);
}

void FLPluginAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(20);
    area.removeFromTop(100); // Space for title and labels

    int knobSize = 100;
    int spacing = 10;

    // 808 Bass section
    auto bassArea = area.removeFromLeft(200);
    bassPitchSlider.setBounds(bassArea.removeFromTop(knobSize + 40).reduced(spacing));
    bassDecaySlider.setBounds(bassArea.removeFromTop(knobSize + 40).reduced(spacing));
    bassDistortionSlider.setBounds(bassArea.removeFromTop(knobSize + 40).reduced(spacing));

    area.removeFromLeft(20); // Spacing

    // Cowbell section
    auto cowbellArea = area.removeFromLeft(200);
    cowbellPitchSlider.setBounds(cowbellArea.removeFromTop(knobSize + 40).reduced(spacing));
    cowbellMixSlider.setBounds(cowbellArea.removeFromTop(knobSize + 40).reduced(spacing));

    area.removeFromLeft(20); // Spacing

    // Hi-hat/Noise section
    auto hihatArea = area.removeFromLeft(200);
    noiseAmountSlider.setBounds(hihatArea.removeFromTop(knobSize + 40).reduced(spacing));
    hihatDecaySlider.setBounds(hihatArea.removeFromTop(knobSize + 40).reduced(spacing));

    // Output Gain at bottom
    auto bottomArea = getLocalBounds().removeFromBottom(80).reduced(20);
    outputGainSlider.setBounds(bottomArea.withSizeKeepingCentre(120, 60));
}
