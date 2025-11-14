#include "PluginProcessor.h"
#include "PluginEditor.h"

FLPluginAudioProcessorEditor::FLPluginAudioProcessorEditor(FLPluginAudioProcessor &p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    // Setup Synth controls
    setupSlider(subLevelSlider, subLevelLabel, "Sub Bass");
    setupSlider(detuneSlider, detuneLabel, "Detune");
    setupSlider(attackSlider, attackLabel, "Attack");
    setupSlider(decaySlider, decayLabel, "Decay");
    setupSlider(sustainSlider, sustainLabel, "Sustain");
    setupSlider(releaseSlider, releaseLabel, "Release");
    setupSlider(distortionSlider, distortionLabel, "Distortion");
    setupSlider(filterSlider, filterLabel, "Filter");
    setupSlider(outputGainSlider, outputGainLabel, "Output");

    subLevelAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getValueTreeState(), "subLevel", subLevelSlider);
    detuneAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getValueTreeState(), "toneDetune", detuneSlider);
    attackAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getValueTreeState(), "attack", attackSlider);
    decayAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getValueTreeState(), "decay", decaySlider);
    sustainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getValueTreeState(), "sustain", sustainSlider);
    releaseAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getValueTreeState(), "release", releaseSlider);
    distortionAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getValueTreeState(), "distortion", distortionSlider);
    filterAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getValueTreeState(), "filterCutoff", filterSlider);
    outputGainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getValueTreeState(), "outputGain", outputGainSlider);

    setSize(750, 400);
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
    g.drawFittedText("PHONK SYNTH", getLocalBounds().removeFromTop(60),
                     juce::Justification::centred, 1);

    // Section labels
    g.setFont(14.0f);
    g.setColour(juce::Colours::cyan);
    g.drawText("OSCILLATOR", 20, 70, 150, 20, juce::Justification::left);
    g.drawText("ENVELOPE", 270, 70, 150, 20, juce::Justification::left);
    g.drawText("FILTER & FX", 520, 70, 150, 20, juce::Justification::left);
}

void FLPluginAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(20);
    area.removeFromTop(95); // Space for title and labels

    int knobSize = 80;
    int spacing = 10;

    // Oscillator section (left)
    auto oscArea = area.removeFromLeft(240);
    auto oscRow1 = oscArea.removeFromTop(knobSize + 35);
    subLevelSlider.setBounds(oscRow1.removeFromLeft(115).reduced(spacing));
    detuneSlider.setBounds(oscRow1.reduced(spacing));

    // Envelope section (middle)
    auto envArea = area.removeFromLeft(240);
    auto envRow1 = envArea.removeFromTop(knobSize + 35);
    attackSlider.setBounds(envRow1.removeFromLeft(115).reduced(spacing));
    decaySlider.setBounds(envRow1.reduced(spacing));
    
    auto envRow2 = envArea.removeFromTop(knobSize + 35);
    sustainSlider.setBounds(envRow2.removeFromLeft(115).reduced(spacing));
    releaseSlider.setBounds(envRow2.reduced(spacing));

    // Filter & FX section (right)
    auto fxArea = area.removeFromLeft(240);
    auto fxRow1 = fxArea.removeFromTop(knobSize + 35);
    distortionSlider.setBounds(fxRow1.removeFromLeft(115).reduced(spacing));
    filterSlider.setBounds(fxRow1.reduced(spacing));
    
    auto fxRow2 = fxArea.removeFromTop(knobSize + 35);
    outputGainSlider.setBounds(fxRow2.removeFromLeft(115).reduced(spacing));
}
