/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
MetricModulatorAudioProcessorEditor::MetricModulatorAudioProcessorEditor (MetricModulatorAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setSize (400, 200);

    // --- Modulation Ratio slider setup ---
    modulationSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    modulationSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 80, 20);
    modulationSlider.setRange (0.5, 2.0, 0.01);
    modulationSlider.setSkewFactorFromMidPoint (1.0);
    modulationSlider.setName ("Modulation Ratio");

    addAndMakeVisible (modulationSlider);

    // Attach slider to processor parameter
    modulationAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "modulationRatio", modulationSlider);
}

MetricModulatorAudioProcessorEditor::~MetricModulatorAudioProcessorEditor() = default;

//==============================================================================
void MetricModulatorAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colours::black);

    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (16.0f));
    g.drawFittedText ("Metmod - Metric Modulator",
                      0, 10, getWidth(), 20,
                      juce::Justification::centred, 1);
}

void MetricModulatorAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced (20);
    modulationSlider.setBounds (area.removeFromTop (150));
}

