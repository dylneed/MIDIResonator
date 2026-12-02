/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
MIDIResonatorAudioProcessor::MIDIResonatorAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
    : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       )
#endif
    , parameters(*this, nullptr, juce::Identifier("MIDIResonator"), { //Constructing the APVTS object
        // Initializes the plugin parameters 
        std::make_unique<juce::AudioParameterFloat> ("bandGain", "Band Gain", -60.0f, 60.0f,18.0f),
        std::make_unique<juce::AudioParameterFloat> ("Q","Q",1.0f,30.0f,12.0f),
        std::make_unique<juce::AudioParameterInt> ("bands","Bands",1,maxBands,10),
        std::make_unique<juce::AudioParameterBool> ("evenHarmonics","Even Harmonics",true),
        std::make_unique<juce::AudioParameterFloat> ("rolloff","Rolloff",0.01f,2.0f,1.5f),
        std::make_unique<juce::AudioParameterInt> ("velocity","Velocity",0,100,100),
        std::make_unique<juce::AudioParameterInt> ("attack","Attack",1,300,5),
        std::make_unique<juce::AudioParameterInt> ("release","Release",1,600,25),
        std::make_unique<juce::AudioParameterInt> ("polyphony","Polyphony",1,maxPolyphony,8),
        std::make_unique<juce::AudioParameterInt> ("cents","Cents",-100,100,0),
        std::make_unique<juce::AudioParameterFloat> ("gain", "Gain", -60.0f, 12.0f, 0.0f),
        std::make_unique<juce::AudioParameterFloat> ("clipping", "Clipping Threshold", 0.0f, 30.0f, 12.0f),
    })
{
    // Grab the pointers for the defined parameters
    bandGainParameter = parameters.getRawParameterValue("bandGain");
    QParameter = parameters.getRawParameterValue("Q");
    bandsParameter = parameters.getRawParameterValue("bands");
    evenHarmonicsParameter = parameters.getRawParameterValue("evenHarmonics");
    rolloffParameter = parameters.getRawParameterValue("rolloff");
    centsParameter = parameters.getRawParameterValue("cents");
    velocityParameter = parameters.getRawParameterValue("velocity");
    attackParameter = parameters.getRawParameterValue("attack");
    releaseParameter = parameters.getRawParameterValue("release");
    polyphonyParameter = parameters.getRawParameterValue("polyphony");
    gainParameter = parameters.getRawParameterValue("gain");
    clippingParameter = parameters.getRawParameterValue("clipping");

    for (int i = 0; i < 128; i++) {
        midiNoteArray[i] = 440.0f * pow(2.0f,(i-69)/12.0f);
        midiADSRFactorArray[i] = 1.0f;
        midiVelocityArray[i] = 0.0f;
    }
}

MIDIResonatorAudioProcessor::~MIDIResonatorAudioProcessor(){}

//==============================================================================
const juce::String MIDIResonatorAudioProcessor::getName() const {return JucePlugin_Name;}

bool MIDIResonatorAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool MIDIResonatorAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool MIDIResonatorAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double MIDIResonatorAudioProcessor::getTailLengthSeconds() const {return 0.0;}

int MIDIResonatorAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int MIDIResonatorAudioProcessor::getCurrentProgram(){return 0;}

void MIDIResonatorAudioProcessor::setCurrentProgram (int index){}

const juce::String MIDIResonatorAudioProcessor::getProgramName (int index){return {};}

void MIDIResonatorAudioProcessor::changeProgramName (int index, const juce::String& newName) {}

//==============================================================================
void MIDIResonatorAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    // Use this method as the place to do any pre-playback
    // initialisation that you need..
    lastSampleRate = sampleRate;
    previousGain = *gainParameter;

    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = samplesPerBlock;
    spec.numChannels = getTotalNumOutputChannels();
    for (int i = 0; i < maxPolyphony;i++){
        for (int j = 0; j < this->maxBands; j++) {
            filters[i][j].prepare(spec);
        }
    }

}

void MIDIResonatorAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool MIDIResonatorAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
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

void MIDIResonatorAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages) {
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    // In case we have more outputs than inputs, this code clears any output
    // channels that didn't contain input data, (because these aren't
    // guaranteed to be empty - they may contain garbage).
    // This is here to avoid people getting screaming feedback
    // when they first compile a plugin, but obviously you don't need to keep
    // this code if your algorithm always overwrites all the output channels.
    int numSamples = buffer.getNumSamples();
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i) buffer.clear (i, 0, numSamples);

    // This is the place where you'd normally do the guts of your plugin's
    // audio processing...
    // Make sure to reset the state if your inner loop is processing
    // the samples and the outer loop is handling the channels.
    // Alternatively, you can process the samples with the channels
    // interleaved by keeping the same state.

    for (const auto metadata : midiMessages) {
        const auto& message = metadata.getMessage();
        if (message.isNoteOn()) MIDIResonatorAudioProcessor::processMidiNoteOn(message);
        else if (message.isNoteOff()) MIDIResonatorAudioProcessor::processMidiNoteOff(message.getNoteNumber());
    }

    maxLinearBandGain = juce::Decibels::decibelsToGain(static_cast<float>(*bandGainParameter));

    int i = 0;
    juce::dsp::AudioBlock<float> block (buffer);
    for (const auto midiNote : midiNoteOnList) {
        MIDIResonatorAudioProcessor::makeBandFilters(filters[i],block,midiNote);
        MIDIResonatorAudioProcessor::processMidiAttack(midiNote,numSamples);
        i++;
    }
    // i = 0;
    // for (const auto midiNote : midiReleaseList) {
    //     if (midiADSRFactorArray[midiNote] > 0) MIDIResonatorAudioProcessor::makeBandFilters(releaseFilters[i],block,midiNote);
    //     MIDIResonatorAudioProcessor::processMidiRelease(midiNote,numSamples);
    //     i++;
    // }

    MIDIResonatorAudioProcessor::gainProcess(buffer);
    MIDIResonatorAudioProcessor::hardClippingProcess(buffer);

}

float normalizeValue(float value,float modifier) {return 1+ ((value - 1) * modifier);}

void MIDIResonatorAudioProcessor::processMidiNoteOn(juce::MidiMessage message) {
    if (midiNoteOnList.size() >= *polyphonyParameter)           
        MIDIResonatorAudioProcessor::processMidiNoteOff(midiNoteOnList.front());
    int note = message.getNoteNumber();
    midiNoteOnList.push_back(note);
    midiVelocityArray[note] = message.getFloatVelocity();
    midiReleaseList.remove(note);
    // midiAttackList.push_back(note);
    midiADSRFactorArray[note] = 0.0f;
}

void MIDIResonatorAudioProcessor::processMidiNoteOff(int midiNote) {
    midiNoteOnList.remove(midiNote);
    // midiAttackList.remove(midiNote);
    midiReleaseList.push_front(midiNote);
    if (midiReleaseList.size() >= maxPolyphony) midiReleaseList.pop_back();
    // midiVelocityArray[midiNote] = 0;
}

void MIDIResonatorAudioProcessor::processMidiAttack(int midiNote,int numSamples) {
    midiADSRFactorArray[midiNote] += (numSamples * 1000.0f)/(*attackParameter * lastSampleRate);
    if (midiADSRFactorArray[midiNote] >= 1.0f) {
        midiADSRFactorArray[midiNote] = 1.0f;
        // midiAttackList.remove(midiNote);
    }
}

void MIDIResonatorAudioProcessor::processMidiRelease(int midiNote, int numSamples) {
    midiADSRFactorArray[midiNote] -= (numSamples * 1000.0f)/(*releaseParameter * lastSampleRate);
    if (midiADSRFactorArray[midiNote] <= 0) {
        midiADSRFactorArray[midiNote] = 0.0f;
        midiVelocityArray[midiNote] = 0;
        midiReleaseList.remove(midiNote);
    }
}

void MIDIResonatorAudioProcessor::makeBandFilters(juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>,juce::dsp::IIR::Coefficients<float>> filterArr[], juce::dsp::AudioBlock<float> block, int midiNote) {
    float baseFrequency = midiNoteArray[midiNote] * pow(2,*centsParameter/1200);
    float baseGain = normalizeValue(maxLinearBandGain,normalizeValue(midiVelocityArray[midiNote] * midiADSRFactorArray[midiNote],*velocityParameter/100.0f));
    for (int j = 0; j < *bandsParameter; j++) {
        float n = *evenHarmonicsParameter ? (j + 1) : ((2 * j) + 1);
        float frequency = baseFrequency * n;
        if (frequency > 19500) continue;
        *filterArr[j].state = *juce::dsp::IIR::Coefficients<float>::makePeakFilter(lastSampleRate, frequency, *QParameter, normalizeValue(baseGain,1/pow(n,3.0 - *rolloffParameter)));
        filterArr[j].process(juce::dsp::ProcessContextReplacing<float>(block));
    }
}

void MIDIResonatorAudioProcessor::gainProcess(juce::AudioBuffer<float>& buffer) {
    float currentGain = *gainParameter;
    if (juce::approximatelyEqual (currentGain, previousGain)) {
        buffer.applyGain (juce::Decibels::decibelsToGain(currentGain));
    } else {
        buffer.applyGainRamp (0, buffer.getNumSamples(), juce::Decibels::decibelsToGain(previousGain), juce::Decibels::decibelsToGain(currentGain));
        previousGain = currentGain;
    }
}

void MIDIResonatorAudioProcessor::hardClippingProcess(juce::AudioBuffer<float>& buffer) {
    float threshold = juce::Decibels::decibelsToGain(static_cast<float>(*clippingParameter));
    for (int channel = 0; channel < buffer.getNumChannels(); ++channel) {
        auto* samples = buffer.getWritePointer (channel);
        for (int i = 0; i < buffer.getNumSamples(); ++i) {
            samples[i] = juce::jlimit (-threshold, threshold, samples[i]);
        }
    }
}

//==============================================================================
bool MIDIResonatorAudioProcessor::hasEditor() const {return true;} // (change this to false if you choose to not supply an editor)

juce::AudioProcessorEditor* MIDIResonatorAudioProcessor::createEditor() {return new MIDIResonatorAudioProcessorEditor (*this,parameters);}

//==============================================================================
void MIDIResonatorAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void MIDIResonatorAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // You should use this method to restore your parameters from this memory block,
    // whose contents will have been created by the getStateInformation() call.
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState.get() != nullptr)
        if (xmlState->hasTagName (parameters.state.getType()))
            parameters.replaceState (juce::ValueTree::fromXml (*xmlState));
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {return new MIDIResonatorAudioProcessor();}
