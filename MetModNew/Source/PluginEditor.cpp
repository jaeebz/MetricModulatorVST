/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

MetModNewAudioProcessorEditor::MetModNewAudioProcessorEditor (MetModNewAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setSize (400, 300);
}

MetModNewAudioProcessorEditor::~MetModNewAudioProcessorEditor() = default;

void MetModNewAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));
    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (15.0f));
    g.drawFittedText ("MetModNew - Hello", getLocalBounds(), juce::Justification::centred, 1);
}

void MetModNewAudioProcessorEditor::resized()
{
}
