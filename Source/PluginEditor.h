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
class MIDIResonatorAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    MIDIResonatorAudioProcessorEditor (MIDIResonatorAudioProcessor&, juce::AudioProcessorValueTreeState& vts);
    ~MIDIResonatorAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

    typedef juce::AudioProcessorValueTreeState::SliderAttachment SliderAttachment;
    typedef juce::AudioProcessorValueTreeState::ButtonAttachment ButtonAttachment;

private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    MIDIResonatorAudioProcessor& audioProcessor;
    juce::AudioProcessorValueTreeState& valueTreeState;
    juce::Slider midiVolume; // [1]
    juce::Label midiVolumeLabel;

    juce::Slider bandGainSlider;
    juce::Label bandGainLabel;
    std::unique_ptr<SliderAttachment> bandGainAttachment;
    juce::Slider QSlider;
    juce::Label QLabel;
    std::unique_ptr<SliderAttachment> QAttachment;
    juce::Slider bandsSlider;
    juce::Label bandsLabel;
    std::unique_ptr<SliderAttachment> bandsAttachment;
    juce::TextButton evenHarmonicsButton;
    std::unique_ptr<ButtonAttachment> evenHarmonicsAttachment;
    juce::Slider rolloffSlider;
    juce::Label rolloffLabel;
    std::unique_ptr<SliderAttachment> rolloffAttachment;
    juce::Slider velocitySlider;
    juce::Label velocityLabel;
    std::unique_ptr<SliderAttachment> velocityAttachment;
    juce::Slider attackSlider;
    juce::Label attackLabel;
    std::unique_ptr<SliderAttachment> attackAttachment;
    juce::Slider releaseSlider;
    juce::Label releaseLabel;
    std::unique_ptr<SliderAttachment> releaseAttachment;
    juce::Slider polyphonySlider;
    juce::Label polyphonyLabel;
    std::unique_ptr<SliderAttachment> polyphonyAttachment;
    juce::Slider centsSlider;
    juce::Label centsLabel;
    std::unique_ptr<SliderAttachment> centsAttachment;
    juce::Slider gainSlider;
    juce::Label gainLabel;
    std::unique_ptr<SliderAttachment> gainAttachment;
    juce::Slider clippingSlider;
    juce::Label clippingLabel;
    std::unique_ptr<SliderAttachment> clippingAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MIDIResonatorAudioProcessorEditor)
};
