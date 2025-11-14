#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

class FLPluginAudioProcessor : public juce::AudioProcessor
{
public:
    FLPluginAudioProcessor();
    ~FLPluginAudioProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

#ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported(const BusesLayout &layouts) const override;
#endif

    void processBlock(juce::AudioBuffer<float> &, juce::MidiBuffer &) override;

    juce::AudioProcessorEditor *createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String &newName) override;

    void getStateInformation(juce::MemoryBlock &destData) override;
    void setStateInformation(const void *data, int sizeInBytes) override;

    // Parameters
    juce::AudioProcessorValueTreeState &getValueTreeState() { return parameters; }

private:
    juce::AudioProcessorValueTreeState parameters;

    // Parameter IDs
    static constexpr const char *BASS_PITCH_ID = "bassPitch";
    static constexpr const char *BASS_DECAY_ID = "bassDecay";
    static constexpr const char *BASS_DISTORTION_ID = "bassDistortion";
    static constexpr const char *COWBELL_PITCH_ID = "cowbellPitch";
    static constexpr const char *COWBELL_MIX_ID = "cowbellMix";
    static constexpr const char *NOISE_AMOUNT_ID = "noiseAmount";
    static constexpr const char *HIHAT_DECAY_ID = "hihatDecay";
    static constexpr const char *OUTPUT_GAIN_ID = "outputGain";

    // DSP - Oscillators
    juce::dsp::Oscillator<float> bassOscillator;
    juce::dsp::Oscillator<float> cowbellOsc1;
    juce::dsp::Oscillator<float> cowbellOsc2;

    // Filters and effects
    juce::dsp::StateVariableTPTFilter<float> bassFilter;
    juce::dsp::StateVariableTPTFilter<float> hihatFilter;
    juce::dsp::WaveShaper<float> distortion;
    juce::dsp::Gain<float> outputGain;

    // Envelopes
    float bassEnvelope = 0.0f;
    float cowbellEnvelope = 0.0f;
    float hihatEnvelope = 0.0f;

    // Sample rate
    double currentSampleRate = 44100.0;

    // Random generator for noise
    juce::Random random;

    // Helper functions
    float generateNoise();
    void processBass(juce::AudioBuffer<float> &buffer);
    void processCowbell(juce::AudioBuffer<float> &buffer);
    void processHihat(juce::AudioBuffer<float> &buffer);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(FLPluginAudioProcessor)
};
