/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
 
 This is a test bit of text to check I've opened the correct file ( you have )
 
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"


//==============================================================================
ReverbExperimentAudioProcessor::ReverbExperimentAudioProcessor()
     : AudioProcessor (BusesProperties()
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                      ), params(apvts)
{
   
}

ReverbExperimentAudioProcessor::~ReverbExperimentAudioProcessor()
{
    
    
}

//==============================================================================
const juce::String ReverbExperimentAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool ReverbExperimentAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool ReverbExperimentAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool ReverbExperimentAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double ReverbExperimentAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int ReverbExperimentAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int ReverbExperimentAudioProcessor::getCurrentProgram()
{
    return 0;
}

void ReverbExperimentAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String ReverbExperimentAudioProcessor::getProgramName (int index)
{
    return {};
}

void ReverbExperimentAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

juce::AudioProcessorParameter* ReverbExperimentAudioProcessor::getBypassParameter() const
{
    return params.bypassParam;
}

//==============================================================================
void ReverbExperimentAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    params.prepareToPlay(sampleRate);
    params.reset();
    
    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = juce::uint32(samplesPerBlock);
    spec.numChannels = 2;
    
// REVERB
    mReverb.prepare(sampleRate);
        
    
// COMPANDER
    
// FILTERS
    
    
    
}

void ReverbExperimentAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool ReverbExperimentAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}
#endif

void ReverbExperimentAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, [[maybe_unused]] juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();
    
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, buffer.getNumSamples());
    
    float* channelDataL = buffer.getWritePointer(0);
    float* channelDataR = buffer.getWritePointer(1);
    
    
    params.update();
    params.smoothen();
    mReverb.update(1.0f, 0.85f);
                        // TEMPORARY VALUES
    
    for (int samp = 0; samp < buffer.getNumSamples(); ++samp )
        {
            
            float dryL = channelDataL[samp];
            float dryR = channelDataR[samp];
            
            float bypassedDryL = dryL;  float bypassedDryR = dryR;
            float wetL = 0.0f;  float wetR = 0.0f;
            
            float outputL = wetL;
            float outputR = wetR;

            if (params.bypassed)
            {
                outputL = bypassedDryL;
                outputR = bypassedDryR;
            }
            
            float mono = dryL + dryR;
            mono = mReverb.process(mono);
            
            wetL = mono; wetR = mono;
            
            outputL = dryL + (0.2f * wetL);
            outputR = dryR + (0.2f * wetR);
            
            // FIXED MIX VALUES WILL BECOME PARAMETER
        
            channelDataL[samp] =  outputL * params.outputGain;
            channelDataR[samp] =  outputR * params.outputGain;
            
            
            
        }
}

//==============================================================================
bool ReverbExperimentAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* ReverbExperimentAudioProcessor::createEditor()
{
    return new ReverbExperimentAudioProcessorEditor (*this);
}

//==============================================================================
void ReverbExperimentAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    copyXmlToBinary(*apvts.copyState().createXml(), destData);
}

void ReverbExperimentAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml.get() != nullptr && xml->hasTagName(apvts.state.getType())) {
        apvts.replaceState(juce::ValueTree::fromXml(*xml));
    }
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new ReverbExperimentAudioProcessor();
}

