/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

//==============================================================================
/**
*/
class MetModNewAudioProcessorEditor  : public juce::AudioProcessorEditor
{
public:
    MetModNewAudioProcessorEditor (MetModNewAudioProcessor&);
    ~MetModNewAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    MetModNewAudioProcessor& audioProcessor;

   // juce::Slider modulationSlider;
   // std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> modulationAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MetModNewAudioProcessorEditor)
};

