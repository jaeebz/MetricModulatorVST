#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class MetricModulatorAudioProcessorEditor  : public juce::AudioProcessorEditor
{
public:
    MetricModulatorAudioProcessorEditor (MetricModulatorAudioProcessor&);
    ~MetricModulatorAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    
private:
    
    juce::AudioParameterFloat* modulationRatioParam = nullptr;
    
    MetricModulatorAudioProcessor& audioProcessor;

    juce::Slider modulationSlider;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> modulationAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MetricModulatorAudioProcessorEditor)
};

