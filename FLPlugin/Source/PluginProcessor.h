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
    static constexpr const char *SUB_LEVEL_ID = "subLevel";
    static constexpr const char *TONE_DETUNE_ID = "toneDetune";
    static constexpr const char *ATTACK_ID = "attack";
    static constexpr const char *DECAY_ID = "decay";
    static constexpr const char *SUSTAIN_ID = "sustain";
    static constexpr const char *RELEASE_ID = "release";
    static constexpr const char *DISTORTION_ID = "distortion";
    static constexpr const char *FILTER_CUTOFF_ID = "filterCutoff";
    static constexpr const char *OUTPUT_GAIN_ID = "outputGain";

    // Filters and effects (shared)
    juce::dsp::StateVariableTPTFilter<float> lowpassFilter;
    juce::dsp::WaveShaper<float> distortion;
    juce::dsp::Gain<float> outputGain;

    // Voice state
    struct Voice
    {
        bool isActive = false;
        int midiNote = 0;
        float envelope = 0.0f;
        float filterEnv = 0.0f;
        float velocity = 1.0f;
        
        // Each voice has its own oscillator phases
        float mainPhase = 0.0f;
        float subPhase = 0.0f;
        float detunePhase = 0.0f;
        
        // ADSR state
        enum class EnvelopeStage { Attack, Decay, Sustain, Release, Off };
        EnvelopeStage stage = EnvelopeStage::Off;
    };

    static constexpr int maxVoices = 8;
    Voice voices[maxVoices];

    // Sample rate
    double currentSampleRate = 44100.0;

    // Random generator for noise
    juce::Random random;

    // Helper functions
    float midiNoteToFrequency(int midiNote);
    void handleMidiMessage(const juce::MidiMessage &message);
    int findFreeVoice();
    void updateEnvelope(Voice& voice, float attack, float decay, float sustain, float release);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(FLPluginAudioProcessor)
};
