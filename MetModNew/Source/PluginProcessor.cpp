/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
MetModNewAudioProcessor::MetModNewAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true))
#endif
{
}

MetModNewAudioProcessor::~MetModNewAudioProcessor() = default;


//==============================================================================
const juce::String MetModNewAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool MetModNewAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool MetModNewAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool MetModNewAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double MetModNewAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int MetModNewAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int MetModNewAudioProcessor::getCurrentProgram()
{
    return 0;
}

void MetModNewAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String MetModNewAudioProcessor::getProgramName (int index)
{
    return {};
}

void MetModNewAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void MetModNewAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    // Use this method as the place to do any pre-playback
    // initialisation that you need..
}

void MetModNewAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool MetModNewAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Some plugin hosts, such as certain GarageBand versions, will only
    // load plugins that support stereo bus layouts.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

void MetModNewAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                          juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    const float modulationRatio = 1.0f;  // temporary: no parameter

    const int numSamples = buffer.getNumSamples();

    juce::MidiBuffer processedMidi;

    for (const auto metadata : midiMessages)
    {
        auto msg             = metadata.getMessage();
        const auto samplePos = metadata.samplePosition;

        int newSamplePos = samplePos;

        if (msg.isNoteOn() || msg.isNoteOff())
        {
            const float offsetFactor = modulationRatio - 1.0f;
            const int   maxOffset    = numSamples / 2;
            const int   offset       = static_cast<int> (offsetFactor * maxOffset);

            newSamplePos = juce::jlimit (0, numSamples - 1, samplePos + offset);

            if (msg.isNoteOn())
            {
                const float vel       = msg.getVelocity();
                const float scaledVel = juce::jlimit (0.0f, 1.0f, vel * modulationRatio);

                msg = juce::MidiMessage::noteOn (msg.getChannel(), msg.getNoteNumber(), scaledVel);
                msg.setTimeStamp (metadata.getMessage().getTimeStamp());
            }
        }

        processedMidi.addEvent (msg, newSamplePos);
    }

    midiMessages.swapWith (processedMidi);
}


//==============================================================================
bool MetModNewAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* MetModNewAudioProcessor::createEditor()
{
    return new MetModNewAudioProcessorEditor (*this);
}

//==============================================================================
void MetModNewAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
}

void MetModNewAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // You should use this method to restore your parameters from this memory block,
    // whose contents will have been created by the getStateInformation() call.
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new MetModNewAudioProcessor();
}
