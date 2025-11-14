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
      parameters(*this, nullptr, juce::Identifier("PhonkSynth"),
                 {
                     std::make_unique<juce::AudioParameterFloat>(SUB_LEVEL_ID, "Sub Bass",
                                                                 juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f), 70.0f,
                                                                 juce::String(), juce::AudioProcessorParameter::genericParameter,
                                                                 [](float value, int)
                                                                 { return juce::String(value, 0) + " %"; }),

                     std::make_unique<juce::AudioParameterFloat>(TONE_DETUNE_ID, "Detune",
                                                                 juce::NormalisableRange<float>(0.0f, 50.0f, 0.1f), 8.0f,
                                                                 juce::String(), juce::AudioProcessorParameter::genericParameter,
                                                                 [](float value, int)
                                                                 { return juce::String(value, 1) + " cents"; }),

                     std::make_unique<juce::AudioParameterFloat>(ATTACK_ID, "Attack",
                                                                 juce::NormalisableRange<float>(0.001f, 2.0f, 0.001f, 0.3f), 0.01f,
                                                                 juce::String(), juce::AudioProcessorParameter::genericParameter,
                                                                 [](float value, int)
                                                                 { return juce::String(value, 3) + " s"; }),

                     std::make_unique<juce::AudioParameterFloat>(DECAY_ID, "Decay",
                                                                 juce::NormalisableRange<float>(0.01f, 3.0f, 0.01f, 0.3f), 0.3f,
                                                                 juce::String(), juce::AudioProcessorParameter::genericParameter,
                                                                 [](float value, int)
                                                                 { return juce::String(value, 2) + " s"; }),

                     std::make_unique<juce::AudioParameterFloat>(SUSTAIN_ID, "Sustain",
                                                                 juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.5f,
                                                                 juce::String(), juce::AudioProcessorParameter::genericParameter,
                                                                 [](float value, int)
                                                                 { return juce::String(value * 100.0f, 0) + " %"; }),

                     std::make_unique<juce::AudioParameterFloat>(RELEASE_ID, "Release",
                                                                 juce::NormalisableRange<float>(0.01f, 5.0f, 0.01f, 0.3f), 0.5f,
                                                                 juce::String(), juce::AudioProcessorParameter::genericParameter,
                                                                 [](float value, int)
                                                                 { return juce::String(value, 2) + " s"; }),

                     std::make_unique<juce::AudioParameterFloat>(DISTORTION_ID, "Distortion",
                                                                 juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f), 40.0f,
                                                                 juce::String(), juce::AudioProcessorParameter::genericParameter,
                                                                 [](float value, int)
                                                                 { return juce::String(value, 0) + " %"; }),

                     std::make_unique<juce::AudioParameterFloat>(FILTER_CUTOFF_ID, "Filter",
                                                                 juce::NormalisableRange<float>(100.0f, 10000.0f, 1.0f, 0.3f), 2000.0f,
                                                                 juce::String(), juce::AudioProcessorParameter::genericParameter,
                                                                 [](float value, int)
                                                                 { return juce::String(value, 0) + " Hz"; }),

                     std::make_unique<juce::AudioParameterFloat>(OUTPUT_GAIN_ID, "Output",
                                                                 juce::NormalisableRange<float>(-24.0f, 12.0f, 0.1f), -3.0f,
                                                                 juce::String(), juce::AudioProcessorParameter::genericParameter,
                                                                 [](float value, int)
                                                                 { return juce::String(value, 1) + " dB"; }),
                 })
{
    // Initialize voices
    for (int i = 0; i < maxVoices; ++i)
    {
        voices[i].isActive = false;
        voices[i].stage = Voice::EnvelopeStage::Off;
        voices[i].mainPhase = 0.0f;
        voices[i].subPhase = 0.0f;
        voices[i].detunePhase = 0.0f;
    }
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
    return true;
}

bool FLPluginAudioProcessor::producesMidi() const
{
    return false;
}

bool FLPluginAudioProcessor::isMidiEffect() const
{
    return false;
}double FLPluginAudioProcessor::getTailLengthSeconds() const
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

    // Prepare filter
    lowpassFilter.prepare(spec);
    lowpassFilter.setType(juce::dsp::StateVariableTPTFilterType::lowpass);
    lowpassFilter.setResonance(0.7f);

    // Prepare distortion
    distortion.prepare(spec);
    distortion.functionToUse = [](float x)
    {
        return std::tanh(x * 2.0f);
    };

    // Prepare output gain
    outputGain.prepare(spec);
    outputGain.setRampDurationSeconds(0.02);

    // Reset voices
    for (int i = 0; i < maxVoices; ++i)
    {
        voices[i].isActive = false;
        voices[i].stage = Voice::EnvelopeStage::Off;
        voices[i].mainPhase = 0.0f;
        voices[i].subPhase = 0.0f;
        voices[i].detunePhase = 0.0f;
    }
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

    // Clear buffer - we're generating sound from scratch
    buffer.clear();

    // Process MIDI events
    for (const auto metadata : midiMessages)
        handleMidiMessage(metadata.getMessage());

    // Get parameters
    float subLevel = parameters.getRawParameterValue(SUB_LEVEL_ID)->load() / 100.0f;
    float detuneCents = parameters.getRawParameterValue(TONE_DETUNE_ID)->load();
    float attack = parameters.getRawParameterValue(ATTACK_ID)->load();
    float decay = parameters.getRawParameterValue(DECAY_ID)->load();
    float sustain = parameters.getRawParameterValue(SUSTAIN_ID)->load();
    float release = parameters.getRawParameterValue(RELEASE_ID)->load();
    float distortionAmount = parameters.getRawParameterValue(DISTORTION_ID)->load() / 100.0f;
    float filterCutoff = parameters.getRawParameterValue(FILTER_CUTOFF_ID)->load();

    lowpassFilter.setCutoffFrequency(filterCutoff);

    float detuneRatio = std::pow(2.0f, detuneCents / 1200.0f);

    // Generate synth sound for each active voice
    int numSamples = buffer.getNumSamples();
    for (int sample = 0; sample < numSamples; ++sample)
    {
        float outputSample = 0.0f;
        int activeVoiceCount = 0;

        for (int v = 0; v < maxVoices; ++v)
        {
            if (voices[v].isActive)
            {
                activeVoiceCount++;
                
                // Update envelope
                updateEnvelope(voices[v], attack, decay, sustain, release);

                // Get note frequency
                float freq = midiNoteToFrequency(voices[v].midiNote);
                float phaseIncrement = freq * juce::MathConstants<float>::twoPi / static_cast<float>(currentSampleRate);

                // Generate oscillator samples using per-voice phases
                // Main sawtooth (range -1 to +1)
                float mainSample = (voices[v].mainPhase / juce::MathConstants<float>::pi) - 1.0f;
                voices[v].mainPhase += phaseIncrement;
                if (voices[v].mainPhase >= juce::MathConstants<float>::twoPi)
                    voices[v].mainPhase -= juce::MathConstants<float>::twoPi;

                // Sub sine (one octave down)
                float subSample = std::sin(voices[v].subPhase);
                voices[v].subPhase += phaseIncrement * 0.5f;
                if (voices[v].subPhase >= juce::MathConstants<float>::twoPi)
                    voices[v].subPhase -= juce::MathConstants<float>::twoPi;

                // Detune sawtooth (range -1 to +1)
                float detuneSample = (voices[v].detunePhase / juce::MathConstants<float>::pi) - 1.0f;
                voices[v].detunePhase += phaseIncrement * detuneRatio;
                if (voices[v].detunePhase >= juce::MathConstants<float>::twoPi)
                    voices[v].detunePhase -= juce::MathConstants<float>::twoPi;

                // Mix oscillators
                float mixedSample = mainSample * 0.4f + subSample * subLevel * 0.6f + detuneSample * 0.4f;

                // Apply envelope
                mixedSample *= voices[v].envelope * voices[v].velocity;

                outputSample += mixedSample;

                // Deactivate voice if envelope is done
                if (voices[v].stage == Voice::EnvelopeStage::Off)
                    voices[v].isActive = false;
            }
        }

        // Normalize by active voice count to prevent clipping
        if (activeVoiceCount > 0)
        {
            outputSample *= 1.0f / std::sqrt(static_cast<float>(activeVoiceCount));
        }

        // Apply distortion
        if (distortionAmount > 0.0f)
        {
            float drive = 1.0f + distortionAmount * 4.0f;
            outputSample = std::tanh(outputSample * drive) / drive;
        }

        // Write to all channels
        for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
            buffer.setSample(channel, sample, outputSample);
    }

    // Apply filter
    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> context(block);
    lowpassFilter.process(context);

    // Apply output gain
    float outputGainValue = parameters.getRawParameterValue(OUTPUT_GAIN_ID)->load();
    outputGain.setGainDecibels(outputGainValue);
    outputGain.process(context);
}

// Helper function implementations
float FLPluginAudioProcessor::midiNoteToFrequency(int midiNote)
{
    return 440.0f * std::pow(2.0f, (midiNote - 69) / 12.0f);
}

void FLPluginAudioProcessor::handleMidiMessage(const juce::MidiMessage &message)
{
    if (message.isNoteOn())
    {
        int note = message.getNoteNumber();
        
        // First, immediately stop any currently playing instance of this note
        for (int i = 0; i < maxVoices; ++i)
        {
            if (voices[i].isActive && voices[i].midiNote == note)
            {
                // Immediately deactivate - no release tail
                voices[i].isActive = false;
                voices[i].stage = Voice::EnvelopeStage::Off;
            }
        }
        
        // Now find a free voice for the new note
        int voice = findFreeVoice();
        if (voice >= 0)
        {
            voices[voice].isActive = true;
            voices[voice].midiNote = note;
            voices[voice].envelope = 0.0f;
            voices[voice].velocity = message.getVelocity() / 127.0f;
            voices[voice].stage = Voice::EnvelopeStage::Attack;
            // Reset oscillator phases for clean start
            voices[voice].mainPhase = 0.0f;
            voices[voice].subPhase = 0.0f;
            voices[voice].detunePhase = 0.0f;
        }
    }
    else if (message.isNoteOff())
    {
        // Find and release matching voice
        int note = message.getNoteNumber();
        for (int i = 0; i < maxVoices; ++i)
        {
            if (voices[i].isActive && voices[i].midiNote == note && 
                voices[i].stage != Voice::EnvelopeStage::Release)
            {
                voices[i].stage = Voice::EnvelopeStage::Release;
                break;
            }
        }
    }
}

int FLPluginAudioProcessor::findFreeVoice()
{
    for (int i = 0; i < maxVoices; ++i)
    {
        if (!voices[i].isActive)
            return i;
    }
    // Steal oldest voice if all are active
    return 0;
}

void FLPluginAudioProcessor::updateEnvelope(Voice &voice, float attack, float decay, float sustain, float release)
{
    float sampleRate = static_cast<float>(currentSampleRate);

    switch (voice.stage)
    {
    case Voice::EnvelopeStage::Attack:
        voice.envelope += 1.0f / (attack * sampleRate);
        if (voice.envelope >= 1.0f)
        {
            voice.envelope = 1.0f;
            voice.stage = Voice::EnvelopeStage::Decay;
        }
        break;

    case Voice::EnvelopeStage::Decay:
        voice.envelope -= (1.0f - sustain) / (decay * sampleRate);
        if (voice.envelope <= sustain)
        {
            voice.envelope = sustain;
            voice.stage = Voice::EnvelopeStage::Sustain;
        }
        break;

    case Voice::EnvelopeStage::Sustain:
        voice.envelope = sustain;
        break;

    case Voice::EnvelopeStage::Release:
        voice.envelope -= sustain / (release * sampleRate);
        if (voice.envelope <= 0.0f)
        {
            voice.envelope = 0.0f;
            voice.stage = Voice::EnvelopeStage::Off;
        }
        break;

    case Voice::EnvelopeStage::Off:
        voice.envelope = 0.0f;
        break;
    }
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
