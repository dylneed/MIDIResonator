/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
MIDIResonatorAudioProcessorEditor::MIDIResonatorAudioProcessorEditor (MIDIResonatorAudioProcessor& p, juce::AudioProcessorValueTreeState& vts)
    : AudioProcessorEditor (&p), audioProcessor (p), valueTreeState (vts)
{
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize (750, 500);

    float labelFontSize = 18.0f;

    addAndMakeVisible (&bandGainSlider);
    bandGainSlider.setSliderStyle(juce::Slider::LinearBar);
    bandGainSlider.setTextBoxStyle (juce::Slider::TextBoxAbove, false, 20, getWidth()-60);
    bandGainSlider.setTextValueSuffix (" dB");
    bandGainSlider.setSkewFactorFromMidPoint(0.0);
    addAndMakeVisible (&bandGainLabel);
    bandGainLabel.setText ("Band Boost/Cut", juce::dontSendNotification);
    bandGainLabel.setFont(juce::FontOptions (labelFontSize));
    bandGainLabel.attachToComponent (&bandGainSlider, false);
    bandGainLabel.setJustificationType (juce::Justification::left);
    bandGainAttachment.reset(new SliderAttachment (valueTreeState, "bandGain", bandGainSlider));

    addAndMakeVisible (&QSlider);
    QSlider.setSliderStyle(juce::Slider::LinearBar);
    QSlider.setTextBoxStyle (juce::Slider::TextBoxAbove, false, 20, getWidth()-60);
    addAndMakeVisible (&QLabel);
    QLabel.setText ("Q Factor", juce::dontSendNotification);
    QLabel.setFont(juce::FontOptions (labelFontSize));
    QLabel.attachToComponent (&QSlider, false);
    QLabel.setJustificationType (juce::Justification::left);
    QAttachment.reset(new SliderAttachment (valueTreeState, "Q", QSlider));

    addAndMakeVisible (&bandsSlider);
    bandsSlider.setSliderStyle(juce::Slider::LinearBar);
    bandsSlider.setTextBoxStyle (juce::Slider::TextBoxAbove, false, 20, getWidth()-60);
    bandsSlider.setTextValueSuffix (" bands");
    addAndMakeVisible (&bandsLabel);
    bandsLabel.setText ("Overtone Bands", juce::dontSendNotification);
    bandsLabel.setFont(juce::FontOptions (labelFontSize));
    bandsLabel.attachToComponent (&bandsSlider, false);
    bandsLabel.setJustificationType (juce::Justification::left);
    bandsAttachment.reset(new SliderAttachment (valueTreeState, "bands", bandsSlider));

    addAndMakeVisible (&evenHarmonicsButton);
    evenHarmonicsButton.setButtonText("All Harmonics");
    evenHarmonicsButton.setConnectedEdges(15);
    evenHarmonicsButton.setToggleable(true);
    evenHarmonicsButton.setToggleState(true,juce::dontSendNotification);
    evenHarmonicsButton.setClickingTogglesState(true);
    evenHarmonicsButton.onStateChange = [this] {
        juce::String harmonics = evenHarmonicsButton.getToggleState() ? "All Harmonics" : "Odd Harmonics";
        evenHarmonicsButton.setButtonText(harmonics); 
    };
    evenHarmonicsAttachment.reset(new ButtonAttachment (valueTreeState, "evenHarmonics", evenHarmonicsButton));
    
    addAndMakeVisible (&rolloffSlider);
    rolloffSlider.setSliderStyle(juce::Slider::LinearBar);
    rolloffSlider.setTextBoxStyle (juce::Slider::TextBoxAbove, false, 20, getWidth()-60);
    addAndMakeVisible (&rolloffLabel);
    rolloffLabel.setText ("Overtone Level", juce::dontSendNotification);
    rolloffLabel.setFont(juce::FontOptions (labelFontSize));
    rolloffLabel.attachToComponent (&rolloffSlider, false);
    rolloffLabel.setJustificationType (juce::Justification::left);
    rolloffAttachment.reset(new SliderAttachment (valueTreeState, "rolloff", rolloffSlider));

    addAndMakeVisible (&velocitySlider);
    velocitySlider.setSliderStyle(juce::Slider::LinearBar);
    velocitySlider.setTextBoxStyle (juce::Slider::TextBoxAbove, false, 20, getWidth()-60);
    velocitySlider.setTextValueSuffix ("%");
    addAndMakeVisible (&velocityLabel);
    velocityLabel.setText ("Velocity Track", juce::dontSendNotification);
    velocityLabel.setFont(juce::FontOptions (labelFontSize));
    velocityLabel.attachToComponent (&velocitySlider, false);
    velocityLabel.setJustificationType (juce::Justification::left);
    velocityAttachment.reset(new SliderAttachment (valueTreeState, "velocity", velocitySlider));
    
    addAndMakeVisible (&attackSlider);
    attackSlider.setSliderStyle(juce::Slider::LinearBar);
    attackSlider.setTextBoxStyle (juce::Slider::TextBoxAbove, false, 20, getWidth()-60);
    attackSlider.setTextValueSuffix (" ms");
    addAndMakeVisible (&attackLabel);
    attackLabel.setText ("Attack", juce::dontSendNotification);
    attackLabel.setFont(juce::FontOptions (labelFontSize));
    attackLabel.attachToComponent (&attackSlider, false);
    attackLabel.setJustificationType (juce::Justification::left);
    attackAttachment.reset(new SliderAttachment (valueTreeState, "attack", attackSlider));

    addAndMakeVisible (&releaseSlider);
    releaseSlider.setSliderStyle(juce::Slider::LinearBar);
    releaseSlider.setTextBoxStyle (juce::Slider::TextBoxAbove, false, 20, getWidth()-60);
    releaseSlider.setTextValueSuffix (" ms");
    addAndMakeVisible (&releaseLabel);
    releaseLabel.setText ("Release", juce::dontSendNotification);
    releaseLabel.setFont(juce::FontOptions (labelFontSize));
    releaseLabel.attachToComponent (&releaseSlider, false);
    releaseLabel.setJustificationType (juce::Justification::left);
    releaseAttachment.reset(new SliderAttachment (valueTreeState, "release", releaseSlider));

    addAndMakeVisible (&polyphonySlider);
    polyphonySlider.setSliderStyle(juce::Slider::LinearBar);
    polyphonySlider.setTextBoxStyle (juce::Slider::TextBoxAbove, false, 20, getWidth()-60);
    polyphonySlider.setTextValueSuffix (" voices");
    addAndMakeVisible (&polyphonyLabel);
    polyphonyLabel.setText ("Max Polyphony", juce::dontSendNotification);
    polyphonyLabel.setFont(juce::FontOptions (labelFontSize));
    polyphonyLabel.attachToComponent (&polyphonySlider, false);
    polyphonyLabel.setJustificationType (juce::Justification::left);
    polyphonyAttachment.reset(new SliderAttachment (valueTreeState, "polyphony", polyphonySlider));

    addAndMakeVisible (&centsSlider);
    centsSlider.setSliderStyle(juce::Slider::LinearBar);
    centsSlider.setTextBoxStyle (juce::Slider::TextBoxAbove, false, 20, getWidth()-60);
    centsSlider.setTextValueSuffix (" cents");
    addAndMakeVisible (&centsLabel);
    centsLabel.setText ("Tuning", juce::dontSendNotification);
    centsLabel.setFont(juce::FontOptions (labelFontSize));
    centsLabel.attachToComponent (&centsSlider, false);
    centsLabel.setJustificationType (juce::Justification::left);
    centsAttachment.reset(new SliderAttachment (valueTreeState, "cents", centsSlider));

    addAndMakeVisible (&gainSlider);
    gainSlider.setSliderStyle(juce::Slider::LinearBarVertical);
    gainSlider.setTextBoxStyle (juce::Slider::TextBoxAbove, false, 20, getWidth()-60);
    gainSlider.setTextValueSuffix (" dB");
    addAndMakeVisible (&gainLabel);
    gainLabel.setText ("Gain", juce::dontSendNotification);
    gainLabel.setFont(juce::FontOptions (labelFontSize));
    gainLabel.attachToComponent (&gainSlider, false);
    gainLabel.setJustificationType (juce::Justification::centred);
    gainAttachment.reset(new SliderAttachment (valueTreeState, "gain", gainSlider));

    addAndMakeVisible (&clippingSlider);
    clippingSlider.setSliderStyle(juce::Slider::LinearBar);
    clippingSlider.setTextBoxStyle (juce::Slider::TextBoxAbove, false, 20, getWidth()-60);
    clippingSlider.setTextValueSuffix (" dB");
    addAndMakeVisible (&clippingLabel);
    clippingLabel.setText ("Max Volume", juce::dontSendNotification);
    clippingLabel.setFont(juce::FontOptions (labelFontSize * 2/3));
    clippingLabel.attachToComponent (&clippingSlider, false);
    clippingLabel.setJustificationType (juce::Justification::centred);
    clippingAttachment.reset(new SliderAttachment (valueTreeState, "clipping", clippingSlider));
}

MIDIResonatorAudioProcessorEditor::~MIDIResonatorAudioProcessorEditor()
{
}

//==============================================================================
void MIDIResonatorAudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (26.0f));
    g.drawFittedText ("MIDI Resonator", 0, 0, getWidth(), 30, juce::Justification::centred, 1);
}

void MIDIResonatorAudioProcessorEditor::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..

    double vSliderWidth = 60;
    double margin = 30;
    double titleHeight = 60;
    double hSliderWidth = getWidth() - (margin * 3) - vSliderWidth;
    double hSliderHeight = ((getHeight() - titleHeight)/(6)) - margin;
    double hSliderHeightOffset = hSliderHeight + 30;

    bandGainSlider.setBounds (margin, (hSliderHeightOffset * 0) + titleHeight, hSliderWidth, hSliderHeight);
    QSlider.setBounds (margin, (hSliderHeightOffset * 1) + titleHeight, hSliderWidth, hSliderHeight);
    bandsSlider.setBounds (margin, (hSliderHeightOffset * 2) + titleHeight, (hSliderWidth * 17/24) - margin, hSliderHeight);
    evenHarmonicsButton.setBounds(margin + (hSliderWidth * 17/24),(hSliderHeightOffset * 2) + titleHeight, (hSliderWidth * 7/24),hSliderHeight);
    rolloffSlider.setBounds (margin, (hSliderHeightOffset * 3) + titleHeight, hSliderWidth, hSliderHeight);
    velocitySlider.setBounds (margin, (hSliderHeightOffset * 4) + titleHeight, (hSliderWidth /3) - margin, hSliderHeight);
    attackSlider.setBounds ((margin * 1.5) + (hSliderWidth /3), (hSliderHeightOffset * 4) + titleHeight, (hSliderWidth /3) - margin, hSliderHeight);
    // releaseSlider.setBounds ((margin * 2) + (hSliderWidth * 2/3), (hSliderHeightOffset * 4) + titleHeight, (hSliderWidth /3) - margin, hSliderHeight);
    polyphonySlider.setBounds (margin, (hSliderHeightOffset * 5) + titleHeight, (hSliderWidth/2) - margin, hSliderHeight);
    centsSlider.setBounds ((margin * 1.5) + (hSliderWidth/2), (hSliderHeightOffset * 5) + titleHeight, (hSliderWidth/2)-(margin/2), hSliderHeight);

    gainSlider.setBounds(margin + hSliderWidth + margin, titleHeight , vSliderWidth, getHeight() - titleHeight - margin - hSliderHeightOffset);
    clippingSlider.setBounds(margin + hSliderWidth + margin, titleHeight + (hSliderHeightOffset * 5) , vSliderWidth, hSliderHeight);
}