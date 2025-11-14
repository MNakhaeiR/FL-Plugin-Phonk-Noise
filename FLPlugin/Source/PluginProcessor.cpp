#include "PluginProcessor.h"
#include "PluginEditor.h"

FLPluginAudioProcessor::FLPluginAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
    : AudioProcessor(BusesProperties()
#if !JucePlugin_IsMidiEffect
#if !JucePlugin_IsSynth
                         .withInput("Input", juce::AudioChannelSet::stereo(), true)
#endif
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true)
#endif
                         ),
#endif
      parameters(*this, nullptr, juce::Identifier("FLPlugin"),
                 {std::make_unique<juce::AudioParameterFloat>(BASS_PITCH_ID, "808 Pitch",
                                                              juce::NormalisableRange<float>(20.0f, 200.0f, 1.0f), 60.0f,
                                                              juce::String(), juce::AudioProcessorParameter::genericParameter,
                                                              [](float value, int)
                                                              { return juce::String(value, 1) + " Hz"; }),

                  std::make_unique<juce::AudioParameterFloat>(BASS_DECAY_ID, "808 Decay",
                                                              juce::NormalisableRange<float>(0.1f, 5.0f, 0.01f), 0.8f,
                                                              juce::String(), juce::AudioProcessorParameter::genericParameter,
                                                              [](float value, int)
                                                              { return juce::String(value, 2) + " s"; }),

                  std::make_unique<juce::AudioParameterFloat>(BASS_DISTORTION_ID, "Distortion",
                                                              juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f), 30.0f,
                                                              juce::String(), juce::AudioProcessorParameter::genericParameter,
                                                              [](float value, int)
                                                              { return juce::String(value, 0) + " %"; }),

                  std::make_unique<juce::AudioParameterFloat>(COWBELL_PITCH_ID, "Cowbell Pitch",
                                                              juce::NormalisableRange<float>(500.0f, 1200.0f, 1.0f), 800.0f,
                                                              juce::String(), juce::AudioProcessorParameter::genericParameter,
                                                              [](float value, int)
                                                              { return juce::String(value, 0) + " Hz"; }),

                  std::make_unique<juce::AudioParameterFloat>(COWBELL_MIX_ID, "Cowbell Mix",
                                                              juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f), 50.0f,
                                                              juce::String(), juce::AudioProcessorParameter::genericParameter,
                                                              [](float value, int)
                                                              { return juce::String(value, 0) + " %"; }),

                  std::make_unique<juce::AudioParameterFloat>(NOISE_AMOUNT_ID, "Noise Amount",
                                                              juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f), 20.0f,
                                                              juce::String(), juce::AudioProcessorParameter::genericParameter,
                                                              [](float value, int)
                                                              { return juce::String(value, 0) + " %"; }),

                  std::make_unique<juce::AudioParameterFloat>(HIHAT_DECAY_ID, "Hi-Hat Decay",
                                                              juce::NormalisableRange<float>(0.01f, 0.5f, 0.01f), 0.05f,
                                                              juce::String(), juce::AudioProcessorParameter::genericParameter,
                                                              [](float value, int)
                                                              { return juce::String(value, 2) + " s"; }),

                  std::make_unique<juce::AudioParameterFloat>(OUTPUT_GAIN_ID, "Output Gain",
                                                              juce::NormalisableRange<float>(-24.0f, 12.0f, 0.1f), -6.0f,
                                                              juce::String(), juce::AudioProcessorParameter::genericParameter,
                                                              [](float value, int)
                                                              { return juce::String(value, 1) + " dB"; })})
{
    // Initialize oscillators
    bassOscillator.initialise([](float x)
                              { return std::sin(x); });
    cowbellOsc1.initialise([](float x)
                           { return std::sin(x); });
    cowbellOsc2.initialise([](float x)
                           { return std::sin(x); });
}

FLPluginAudioProcessor::~FLPluginAudioProcessor()
{
}

const juce::String FLPluginAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool FLPluginAudioProcessor::acceptsMidi() const
{
#if JucePlugin_WantsMidiInput
    return true;
#else
    return false;
#endif
}

bool FLPluginAudioProcessor::producesMidi() const
{
#if JucePlugin_ProducesMidiOutput
    return true;
#else
    return false;
#endif
}

bool FLPluginAudioProcessor::isMidiEffect() const
{
#if JucePlugin_IsMidiEffect
    return true;
#else
    return false;
#endif
}

double FLPluginAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int FLPluginAudioProcessor::getNumPrograms()
{
    return 1;
}

int FLPluginAudioProcessor::getCurrentProgram()
{
    return 0;
}

void FLPluginAudioProcessor::setCurrentProgram(int index)
{
}

const juce::String FLPluginAudioProcessor::getProgramName(int index)
{
    return {};
}

void FLPluginAudioProcessor::changeProgramName(int index, const juce::String &newName)
{
}

void FLPluginAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;

    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = samplesPerBlock;
    spec.numChannels = getTotalNumOutputChannels();

    // Prepare oscillators
    bassOscillator.prepare(spec);
    cowbellOsc1.prepare(spec);
    cowbellOsc2.prepare(spec);

    // Prepare filters
    bassFilter.prepare(spec);
    bassFilter.setType(juce::dsp::StateVariableTPTFilterType::lowpass);
    bassFilter.setCutoffFrequency(500.0f);

    hihatFilter.prepare(spec);
    hihatFilter.setType(juce::dsp::StateVariableTPTFilterType::highpass);
    hihatFilter.setCutoffFrequency(8000.0f);

    // Prepare distortion
    distortion.prepare(spec);
    distortion.functionToUse = [](float x)
    { return std::tanh(x * 3.0f); };

    // Prepare output gain
    outputGain.prepare(spec);
    outputGain.setRampDurationSeconds(0.02);

    // Reset envelopes
    bassEnvelope = 1.0f;
    cowbellEnvelope = 1.0f;
    hihatEnvelope = 1.0f;
}

void FLPluginAudioProcessor::releaseResources()
{
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool FLPluginAudioProcessor::isBusesLayoutSupported(const BusesLayout &layouts) const
{
#if JucePlugin_IsMidiEffect
    juce::ignoreUnused(layouts);
    return true;
#else
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono() && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

#if !JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
#endif

    return true;
#endif
}
#endif

void FLPluginAudioProcessor::processBlock(juce::AudioBuffer<float> &buffer, juce::MidiBuffer &midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    // Clear buffer - we're generating sound from scratch
    buffer.clear();

    // Generate phonk sounds
    processBass (buffer);
    processCowbell (buffer);
    processHihat (buffer);
    
    // Apply output gain
    float outputGainValue = parameters.getRawParameterValue (OUTPUT_GAIN_ID)->load();
    outputGain.setGainDecibels (outputGainValue);
    
    juce::dsp::AudioBlock<float> block (buffer);
    juce::dsp::ProcessContextReplacing<float> context (block);
    outputGain.process (context);
}

// Helper function implementations
float FLPluginAudioProcessor::generateNoise()
{
    return random.nextFloat() * 2.0f - 1.0f;
}

void FLPluginAudioProcessor::processBass (juce::AudioBuffer<float>& buffer)
{
    float bassPitch = parameters.getRawParameterValue (BASS_PITCH_ID)->load();
    float bassDecay = parameters.getRawParameterValue (BASS_DECAY_ID)->load();
    float distortionAmount = parameters.getRawParameterValue (BASS_DISTORTION_ID)->load() / 100.0f;
    
    int numSamples = buffer.getNumSamples();
    float decayRate = std::exp(-1.0f / (bassDecay * currentSampleRate));
    
    for (int sample = 0; sample < numSamples; ++sample)
    {
        // Pitch envelope - 808 style pitch sweep
        float pitchMod = bassPitch * (1.0f + bassEnvelope * 0.5f);
        bassOscillator.setFrequency (pitchMod);
        
        // Generate bass tone
        float bassSignal = bassOscillator.processSample (0.0f) * bassEnvelope;
        
        // Apply distortion
        bassSignal = std::tanh (bassSignal * (1.0f + distortionAmount * 5.0f));
        
        // Decay envelope
        bassEnvelope *= decayRate;
        
        // Add to buffer
        for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
        {
            buffer.addSample (channel, sample, bassSignal * 0.5f);
        }
    }
    
    // Reset envelope when it gets very small
    if (bassEnvelope < 0.001f)
        bassEnvelope = 1.0f;
}

void FLPluginAudioProcessor::processCowbell (juce::AudioBuffer<float>& buffer)
{
    float cowbellPitch = parameters.getRawParameterValue (COWBELL_PITCH_ID)->load();
    float cowbellMix = parameters.getRawParameterValue (COWBELL_MIX_ID)->load() / 100.0f;
    
    int numSamples = buffer.getNumSamples();
    float decayRate = 0.9995f; // Fast decay for metallic sound
    
    cowbellOsc1.setFrequency (cowbellPitch);
    cowbellOsc2.setFrequency (cowbellPitch * 1.5f); // Fifth above
    
    for (int sample = 0; sample < numSamples; ++sample)
    {
        // Generate two metallic tones
        float tone1 = cowbellOsc1.processSample (0.0f);
        float tone2 = cowbellOsc2.processSample (0.0f);
        
        float cowbellSignal = (tone1 + tone2 * 0.7f) * cowbellEnvelope * cowbellMix;
        
        // Decay envelope
        cowbellEnvelope *= decayRate;
        
        // Add to buffer
        for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
        {
            buffer.addSample (channel, sample, cowbellSignal * 0.3f);
        }
    }
    
    // Reset envelope
    if (cowbellEnvelope < 0.001f)
        cowbellEnvelope = 1.0f;
}

void FLPluginAudioProcessor::processHihat (juce::AudioBuffer<float>& buffer)
{
    float hihatDecay = parameters.getRawParameterValue (HIHAT_DECAY_ID)->load();
    float noiseAmount = parameters.getRawParameterValue (NOISE_AMOUNT_ID)->load() / 100.0f;
    
    int numSamples = buffer.getNumSamples();
    float decayRate = std::exp(-1.0f / (hihatDecay * currentSampleRate));
    
    for (int sample = 0; sample < numSamples; ++sample)
    {
        // Generate filtered noise for hi-hat
        float noise = generateNoise() * hihatEnvelope * noiseAmount;
        
        // Decay envelope
        hihatEnvelope *= decayRate;
        
        // Add to buffer
        for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
        {
            buffer.addSample (channel, sample, noise * 0.2f);
        }
    }
    
    // Reset envelope
    if (hihatEnvelope < 0.001f)
        hihatEnvelope = 1.0f;
}

bool FLPluginAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor *FLPluginAudioProcessor::createEditor()
{
    return new FLPluginAudioProcessorEditor(*this);
}

void FLPluginAudioProcessor::getStateInformation(juce::MemoryBlock &destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void FLPluginAudioProcessor::setStateInformation(const void *data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));

    if (xmlState.get() != nullptr)
        if (xmlState->hasTagName(parameters.state.getType()))
            parameters.replaceState(juce::ValueTree::fromXml(*xmlState));
}

juce::AudioProcessor *JUCE_CALLTYPE createPluginFilter()
{
    return new FLPluginAudioProcessor();
}
