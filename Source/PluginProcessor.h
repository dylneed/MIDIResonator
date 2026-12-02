/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

//==============================================================================
/**
*/
class MIDIResonatorAudioProcessor : public juce::AudioProcessor
{
public:
    //==============================================================================
    MIDIResonatorAudioProcessor();
    ~MIDIResonatorAudioProcessor() override;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;
    const static inline int maxPolyphony = 24;
    const static inline int maxBands = 32;

    juce::String helpText;
private:
    //==============================================================================
    juce::AudioProcessorValueTreeState parameters;
    std::atomic<float>* bandGainParameter = nullptr;
    std::atomic<float>* QParameter = nullptr;
    std::atomic<float>* bandsParameter = nullptr;
    std::atomic<float>* evenHarmonicsParameter = nullptr;
    std::atomic<float>* rolloffParameter = nullptr;
    std::atomic<float>* velocityParameter = nullptr;
    std::atomic<float>* attackParameter = nullptr;
    std::atomic<float>* releaseParameter = nullptr;
    std::atomic<float>* polyphonyParameter = nullptr;
    std::atomic<float>* centsParameter = nullptr;
    std::atomic<float>* gainParameter = nullptr;
    std::atomic<float>* clippingParameter = nullptr;

    float maxLinearBandGain;

    float midiNoteArray[128];

    float midiVelocityArray[128];
    double midiADSRFactorArray[128];
    std::list<int> midiNoteOnList;
    std::list<int> midiAttackList;
    std::list<int> midiReleaseList;

    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>,juce::dsp::IIR::Coefficients<float>> filters[maxPolyphony][maxBands];
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>,juce::dsp::IIR::Coefficients<float>> attackFilters[maxPolyphony][maxBands];
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>,juce::dsp::IIR::Coefficients<float>> releaseFilters[maxPolyphony][maxBands];
    double lastSampleRate; 
    float previousGain;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MIDIResonatorAudioProcessor);

    void processMidiNoteOff(int midiNote);
    void processMidiNoteOn(juce::MidiMessage message);
    void processMidiAttack(int midiNote, int numSamples);
    void processMidiRelease(int midiNote, int numSamples);
    void makeBandFilters(juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> filterArr[], juce::dsp::AudioBlock<float> block, int midiNote);
    void gainProcess(juce::AudioBuffer<float>& buffer);
    void hardClippingProcess(juce::AudioBuffer<float>& buffer);
};
