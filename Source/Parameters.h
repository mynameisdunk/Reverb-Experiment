#pragma once
#include <JuceHeader.h>

const juce::ParameterID bypassParamID {"bypass", 1};
const juce::ParameterID reverbFeedbackParamID {"reverbFeedback", 1};
const juce::ParameterID brightnessParamID {"brightness", 1};
const juce::ParameterID highPassParamID {"highPass", 1};


class Parameters
{
public:
    Parameters(juce::AudioProcessorValueTreeState& apvts);
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    
    void update() noexcept;
    void prepareToPlay(double sampleRate) noexcept;
    void reset() noexcept;
    void smoothen() noexcept;
    
//PARAMETER INITIALISERS
    
    float reverbFeedback = 0.5f;
    float brightness = 8000.0f;
    float highPassCutoff = 80.0f;
    
    bool bypassed = false;
    
    juce::AudioParameterBool* bypassParam;
    
private:
    
    juce::AudioParameterFloat* reverbFeedbackParam;
    juce::LinearSmoothedValue<float> reverbFeedbackSmoother;
    
    juce::AudioParameterFloat* brightnessParam;
    juce::LinearSmoothedValue<int> brightnessSmoother;
    
    juce::AudioParameterFloat* highPassParam;
    juce::LinearSmoothedValue<int>highPassSmoother;
};
